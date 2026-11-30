module basicboard;
import <memory>;
import <vector>;
import block;
import view;
import board;

bool BasicBoard::canPlace(const std::vector<Position>&, Position) const {
    // todo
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
bool BasicBoard::spawnBlock(std::unique_ptr<Block>) {
    // todo
}
bool BasicBoard::replaceCurrentBlock(std::unique_ptr<Block>) {
    // todo
}
DropResult BasicBoard::dropStar(std::unique_ptr<Block>) {
    // todo
}
bool BasicBoard::tryMoveDown() {
    // todo
}
BoardView BasicBoard::draw() const {
    // todo
}
