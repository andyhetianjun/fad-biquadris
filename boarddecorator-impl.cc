module boarddecorator;
import <memory>;
import <utility>;
import board;
import block;
import view;

using namespace std;

BoardDecorator::BoardDecorator(unique_ptr<Board> board) : wrapped{std::move(board)} {}

BoardDecorator::~BoardDecorator() = default;

// Everything returns the method for of the wrapped object.

unique_ptr<Board> BoardDecorator::releaseWrapped() {
    return std::move(wrapped);
}

MoveResult BoardDecorator::move(Direction dir, int multiplier) {
    return wrapped->move(dir, multiplier);
}

MoveResult BoardDecorator::rotate(Rotation dir, int multiplier) {
    return wrapped->rotate(dir, multiplier);
}

DropResult BoardDecorator::drop() {
    return wrapped->drop();
}

DropResult BoardDecorator::clearRows() {
    return wrapped->clearRows();
}

bool BoardDecorator::spawnBlock(unique_ptr<Block> block) {
    return wrapped->spawnBlock(std::move(block));
}

bool BoardDecorator::replaceCurrentBlock(unique_ptr<Block> block) {
    return wrapped->replaceCurrentBlock(std::move(block));
}

DropResult BoardDecorator::dropStar(unique_ptr<Block> block) {
    return wrapped->dropStar(std::move(block));
}

bool BoardDecorator::tryMoveDown() {
    return wrapped->tryMoveDown();
}

BoardView BoardDecorator::draw() const {
    return wrapped->draw();
}
