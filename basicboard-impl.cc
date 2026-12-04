module basicboard;
import <memory>;
import <vector>;
import <map>;
import <utility>;
import block;
import view;
import board;

using namespace std;

// anchor is the absolute bottom-left cell coord of the Block's bounding rectangle
// cells contains four cell coordinates relative to the anchor.
// --> This choice promotes high cohesion and low coupling.
//     Block only needs to manage its shape/rotation and BasicBoard manages its location.
bool BasicBoard::canPlace(const vector<Position>& cells, Position anchor) const {
    // Calculate each cell's absolute position
    for (const Position& cell : cells) {
        int x = anchor.x + cell.x;
        int y = anchor.y + cell.y;

        if (x < 0 || x >= BOARDCOLS || y < 0 || y >= BOARDROWS) {  // Outside the grid
            return false;
        }

        if (grid[y][x] != 0) {  // Overlapping with another block
            return false;
        }
    }

    return true;
}

// start is a copy, so moving it down never moves the real block
Position BasicBoard::landingPosition(const vector<Position>& cells, Position start) const {
    while (canPlace(cells, Position{start.x, start.y - 1})) {
        --start.y;
    }
    return start;
}

MoveResult BasicBoard::move(Direction dir, int multiplier) {
    MoveResult result;

    // Safeguard
    if (!currentBlock || multiplier <= 0) {
        return result;
    }

    // Change in direction
    int dx = 0;
    int dy = 0;

    // Uses our enum :)
    switch (dir) {
        case Direction::Left:
            dx = -1;
            break;
        case Direction::Right:
            dx = 1;
            break;
        case Direction::Down:
            dy = -1;
            break;
    }

    // Checks if the movement is valid.
    for (int i = 0; i < multiplier; ++i) {
        Position candidate{currentPosition.x + dx, currentPosition.y + dy};

        if (!canPlace(currentBlock->getCells(), candidate)) {
            break;
        }

        // Moves the block every iteration so it goes all the way until it can't (for multipliers)
        currentPosition = candidate;
        result.moved = true;
    }

    // Heaviness for blocks is generated at levels 3 and 4.
    if (currentBlock->isHeavy()) {
        if (tryMoveDown()) {
            result.moved = true;
        }
    }

    return result;
}

MoveResult BasicBoard::rotate(Rotation dir, int multiplier) {
    MoveResult result;

    // Safeguard
    if (!currentBlock || multiplier <= 0) {
        return result;
    }

    // enum
    bool clockwise = (dir == Rotation::Clockwise);

    // Checks if the rotation is valid
    for (int i = 0; i < multiplier; ++i) {
        vector<Position> candidate = currentBlock->rotatedCells(clockwise);

        if (!canPlace(candidate, currentPosition)) {
            break;
        }

        // Rotates the block every iteration until it can't (for multipliers)
        if (clockwise) {
            currentBlock->rotateCW();
        } else {
            currentBlock->rotateCCW();
        }

        result.moved = true;
    }

    // Heaviness for blocks is generated at levels 3 and 4.
    if (currentBlock->isHeavy()) {
        if (tryMoveDown()) {
            result.moved = true;
        }
    }

    return result;
}

DropResult BasicBoard::drop() {
    if (!currentBlock) {
        return {};  // Return default member values
    }

    // Move the block down as far as possible.
    while (tryMoveDown()) {
    }

    int id = nextBlockId++;  // This makes sure that every landed block gets a unique ID

    int remainingCells = static_cast<int>(currentBlock->getCells().size());

    // Record the block's ID in the grid.
    for (const Position& cell : currentBlock->getCells()) {
        int x = currentPosition.x + cell.x;
        int y = currentPosition.y + cell.y;

        grid[y][x] = id;
    }

    // Transfer ownership to landedBlocks.
    landedBlocks.emplace(id, LandedBlock{std::move(currentBlock), remainingCells});

    // Check if the drop resulted in any cleared rows
    DropResult result = clearRows();

    result.placed = true;

    return result;
}

DropResult BasicBoard::clearRows() {
    DropResult result;

    int y = 0;

    while (y < BOARDROWS) {
        bool full = true;

        // Check whether the row is full.
        for (int x = 0; x < BOARDCOLS; ++x) {
            if (grid[y][x] == 0) {
                full = false;
                break;
            }
        }

        if (!full) {
            ++y;
            continue;
        }

        // Update the remaining cell count of each block.
        for (int x = 0; x < BOARDCOLS; ++x) {
            int id = grid[y][x];

            LandedBlock& landed = landedBlocks.at(id);

            --landed.remainingCells;

            // The entire block has been cleared, so record its level for scoring
            //  and remove it from landedBlocks.
            if (landed.remainingCells == 0) {
                result.clearedBlockLevels.push_back(
                    // Record its generated level for scoring purposes
                    landed.block->getGeneratedLevel());

                landedBlocks.erase(id);
            }
        }

        // Shift every row above the cleared row down.
        for (int row = y; row < BOARDROWS - 1; ++row) {
            for (int x = 0; x < BOARDCOLS; ++x) {
                grid[row][x] = grid[row + 1][x];
            }
        }

        // Empty the top row.
        for (int x = 0; x < BOARDCOLS; ++x) {
            grid[BOARDROWS - 1][x] = 0;
        }

        ++result.rowsCleared;
        // Do not increment y here since the row shifted down may also be full.
    }

    return result;
}

bool BasicBoard::spawnBlock(unique_ptr<Block> block) {
    Position spawn{0, SPAWNY};  // Top-left, below the three reserve rows

    // Check if the block can fit at its initial spawn position.
    if (!block || !canPlace(block->getCells(), spawn)) {
        return false;  // If not, then loss
    }

    // Transfer ownership of the new block to the board.
    currentBlock = std::move(block);
    currentPosition = spawn;

    return true;
}

bool BasicBoard::replaceCurrentBlock(unique_ptr<Block> block) {
    return spawnBlock(std::move(block));
}

DropResult BasicBoard::dropStar(unique_ptr<Block> block) {
    Position position{BOARDCOLS / 2, SPAWNY};

    if (!block || !canPlace(block->getCells(), position)) {
        return {};  // If this happens, lose.
    }

    // Move the StarBlock down as far as possible.
    while (true) {
        Position candidate{position.x, position.y - 1};

        if (!canPlace(block->getCells(), candidate)) {
            break;
        }

        position = candidate;
    }

    int id = nextBlockId++;

    int remainingCells = static_cast<int>(block->getCells().size());

    // Record the block's ID in the grid.
    for (const Position& cell : block->getCells()) {
        int x = position.x + cell.x;
        int y = position.y + cell.y;

        grid[y][x] = id;
    }

    // transfer ownership to landedBlocks.
    landedBlocks.emplace(id, LandedBlock{std::move(block), remainingCells});

    DropResult result = clearRows();
    result.placed = true;

    return result;
}

bool BasicBoard::tryMoveDown() {
    // Safeguard
    if (!currentBlock) {
        return false;
    }

    // Candidate position one row below the current position.
    Position candidate{currentPosition.x, currentPosition.y - 1};

    // Check if downword movement is valid
    if (!canPlace(currentBlock->getCells(), candidate)) {
        return false;
    }

    // Move the block down without triggering any heaviness effects.
    currentPosition = candidate;
    return true;
}

BoardView BasicBoard::draw() const {
    BoardView result;

    // draw landed blocks
    for (int y = 0; y < BOARDROWS; ++y) {
        for (int x = 0; x < BOARDCOLS; ++x) {
            int id = grid[y][x];

            if (id != 0) {
                result.cells[y][x] = landedBlocks.at(id).block->getType();
            }
        }
    }

    if (currentBlock) {
        // ghost of where the current block would land if dropped
        Position ghost = landingPosition(currentBlock->getCells(), currentPosition);

        for (const Position& cell : currentBlock->getCells()) {
            result.cells[ghost.y + cell.y][ghost.x + cell.x] = GHOSTCELL;
        }
        // real block is drawn after ghost so it wins in case of overlap
        for (const Position& cell : currentBlock->getCells()) {
            int x = currentPosition.x + cell.x;
            int y = currentPosition.y + cell.y;

            result.cells[y][x] = currentBlock->getType();
        }
    }

    return result;
}
