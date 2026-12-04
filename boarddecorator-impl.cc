module boarddecorator;
import <memory>;
import <utility>;
import board;
import block;
import view;

using namespace std;


// ctor takes ownership of the board its wrapping unique_ptr cant be copied only moved
// has to be std::move cause Board::move hides plain move inside the class
BoardDecorator::BoardDecorator(unique_ptr<Board> board) : wrapped{std::move(board)} {}

// pure virtual dtor still needs a body, default is enough since unique_ptr frees the wrapped board itself
BoardDecorator::~BoardDecorator() = default;

// moves the wrapped board out to the caller
// after this wrapped is nullptr so destroying the decorator doesnt take the real board with it
unique_ptr<Board> BoardDecorator::releaseWrapped() {
    return std::move(wrapped);
}

// everything below just forwards to the wrapped board
// so blind and heavy only override what they change and the rest acts like the board underneath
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
