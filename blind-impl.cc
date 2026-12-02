module blind;
import <memory>;
import <utility>;
import board;
import view;
import boarddecorator;

Blind::Blind(std::unique_ptr<Board> board) : BoardDecorator{std::move(board)} {}

BoardView Blind::draw() const {
    BoardView result = wrapped->draw();

    // Mask playable rows 3-12 and columns 3-9, excluding the three reserve rows.
    for (int y = 3; y <= 12; ++y) {
        for (int x = 2; x <= 8; ++x) {
            result.cells[y][x] = '?';
        }
    }
    return result;
}
