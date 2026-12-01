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
MoveResult BasicBoard::move(Direction, int) {
    // todo
}
MoveResult BasicBoard::rotate(Rotation, int) {
    // todo
}
DropResult BasicBoard::drop() {
    // todo
}
DropResult BasicBoard::clearRows() {
    // todo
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
DropResult BasicBoard::dropStar(std::unique_ptr<Block>) {
    // todo
}
bool BasicBoard::tryMoveDown() {
    // todo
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
