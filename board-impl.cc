// implement shared Board methods

module board;
import <memory>;

std::unique_ptr<Board> Board::releaseWrapped() { return nullptr; }
