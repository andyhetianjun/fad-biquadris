module basicboard;
import <memory>;
import <vector>;
import <map>;
import <utility>;
import block;
import view;
import board;

bool BasicBoard::canPlace(const std::vector<Position>& cells, Position anchor) const {
    for (const Position& cell : cells) {
        int x = anchor.x + cell.x;
        int y = anchor.y + cell.y;

        if (x < 0 || x >= BoardWidth ||
            y < 0 || y >= BoardHeight) {
            return false;
        }

        if (grid[y][x] != 0) {
            return false;
        }
    }

    return true;
}

MoveResult BasicBoard::move(Direction dir, int multiplier) {
    MoveResult result;

    if (!currentBlock || multiplier <= 0) {
        return result;
    }

    int dx = 0;
    int dy = 0;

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

    for (int i = 0; i < multiplier; ++i) {
        Position candidate{
            currentPosition.x + dx,
            currentPosition.y + dy};

        if (!canPlace(currentBlock->getCells(), candidate)) {
            break;
        }

        currentPosition = candidate;
        result.moved = true;
    }

    // heaviness for blocks generated at levels 3 and 4.
    if (currentBlock->isHeavy()) {
        if (tryMoveDown()) {
            result.moved = true;
        }
    }

    return result;
}

MoveResult BasicBoard::rotate(Rotation dir, int multiplier) {
    MoveResult result;

    if (!currentBlock || multiplier <= 0) {
        return result;
    }

    bool clockwise = (dir == Rotation::Clockwise);

    for (int i = 0; i < multiplier; ++i) {
        std::vector<Position> candidate =
            currentBlock->rotatedCells(clockwise);

        if (!canPlace(candidate, currentPosition)) {
            break;
        }

        if (clockwise) {
            currentBlock->rotateCW();
        } else {
            currentBlock->rotateCCW();
        }

        result.moved = true;
    }

    if (currentBlock->isHeavy()) {
        if (tryMoveDown()) {
            result.moved = true;
        }
    }

    return result;
}

DropResult BasicBoard::drop() {
    if (!currentBlock) {
        return {};
    }

    // Move the block down as far as possible.
    while (tryMoveDown()) {}

    int id = nextBlockId++; // This makes sure that every landed block gets a unique ID

    int remainingCells = static_cast<int>(currentBlock->getCells().size());

    // Record the block's ID in the grid.
    for (const Position& cell : currentBlock->getCells()) {
        int x = currentPosition.x + cell.x;
        int y = currentPosition.y + cell.y;

        grid[y][x] = id;
    }

    // Transfer ownership to landedBlocks.
    landedBlocks.emplace(
        id,
        LandedBlock{std::move(currentBlock), remainingCells}
    );

    DropResult result = clearRows();
    result.placed = true;

    return result;
}

DropResult BasicBoard::clearRows() {
    DropResult result;

    int y = 0;

    while (y < BoardHeight) {
        bool full = true;

        // Check whether the row is full.
        for (int x = 0; x < BoardWidth; ++x) {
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
        for (int x = 0; x < BoardWidth; ++x) {
            int id = grid[y][x];

            LandedBlock& landed = landedBlocks.at(id);

            --landed.remainingCells;

            if (landed.remainingCells == 0) {
                result.clearedBlockLevels.push_back(
                    landed.block->getGeneratedLevel()
                );

                landedBlocks.erase(id);
            }
        }

        // Shift every row above the cleared row down.
        for (int row = y; row < BoardHeight - 1; ++row) {
            for (int x = 0; x < BoardWidth; ++x) {
                grid[row][x] = grid[row + 1][x];
            }
        }

        // Empty the top row.
        for (int x = 0; x < BoardWidth; ++x) {
            grid[BoardHeight - 1][x] = 0;
        }

        ++result.rowsCleared;
    }

    return result;
}

bool BasicBoard::spawnBlock(std::unique_ptr<Block> block) {
    Position spawn{0, SpawnY};

    if (!block || !canPlace(block->getCells(), spawn)) {
        return false;
    }

    currentBlock = std::move(block);
    currentPosition = spawn;

    return true;
}

bool BasicBoard::replaceCurrentBlock(std::unique_ptr<Block> block) {
    return spawnBlock(std::move(block));
}

DropResult BasicBoard::dropStar(std::unique_ptr<Block> block) {
    Position position{BoardWidth / 2, SpawnY};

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

    int remainingCells =
        static_cast<int>(block->getCells().size());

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
    if (!currentBlock) {
        return false;
    }

    Position candidate{currentPosition.x, currentPosition.y - 1};

    if (!canPlace(currentBlock->getCells(), candidate)) {
        return false;
    }

    currentPosition = candidate;
    return true;
}

BoardView BasicBoard::draw() const {
    BoardView result;

    // draw landed blocks
    for (int y = 0; y < BoardHeight; ++y) {
        for (int x = 0; x < BoardWidth; ++x) {
            int id = grid[y][x];

            if (id != 0) {
                result.cells[y][x] = landedBlocks.at(id).block->getType();
            }
        }
    }

    if (currentBlock) {
        for (const Position& cell : currentBlock->getCells()) {
            int x = currentPosition.x + cell.x;
            int y = currentPosition.y + cell.y;

            result.cells[y][x] = currentBlock->getType();
        }
    }

    return result;
}
