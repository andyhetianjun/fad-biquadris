module heavy;
import <memory>;
import <utility>;
import board;
import boarddecorator;

Heavy::Heavy(std::unique_ptr<Board> board) : BoardDecorator{std::move(board)} {}

MoveResult Heavy::move(Direction dir, int multiplier) {
    MoveResult result = wrapped->move(dir, multiplier);

    if (multiplier <= 0 || dir == Direction::Down || result.needsDrop) {
        return result;
    }

    // This won't trigger the natural heaviness in levels 3/4.
    for (int i = 0; i < 2; ++i) {   // I hope 2 isn't a magic number (heaviness is 2 rows down)
        if (!wrapped->tryMoveDown()){
            result.needsDrop = true;
            break;
        }
        result.moved = true;
    }

    return result;
}
