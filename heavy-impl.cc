module heavy;
import <memory>;
import <utility>;
import board;
import boarddecorator;

// how many rows block falls after each left/right 
const int HEAVYROWS = 2 ;

// ctor just gives the board to boarddecorator which owns it
Heavy::Heavy(std::unique_ptr<Board> board) : BoardDecorator{std::move(board)} {}

MoveResult Heavy::move(Direction dir, int multiplier) {
    // normal move first
    MoveResult result = wrapped->move(dir, multiplier);

    // skip if nothing was asked, it was already down, or already has to drop
    if (multiplier <= 0 || dir == Direction::Down || result.needsDrop) {
        return result;
    }

    // This won't trigger the natural heaviness in levels 3/4.
    for (int i = 0; i < HEAVYROWS; ++i) {  
        // cant fall all the way so we say its dropped
        // we just report it and game does the actual drop
        if (!wrapped->tryMoveDown()){
            result.needsDrop = true;
            break;
        }
        result.moved = true;
    }

    return result;
}
