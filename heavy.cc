// heavy special action
// every left/right move the block also falls 2 rows
// if it cant fall 2 rows it gets dropped
// lasts until that players next drop
//
// design: decorator that only overrides move()
//  - rotate, drop, draw etc all just forward to the wrapped board
//  - separate from level 3/4 heaviness (thats a flag on Block that basicboard checks)
//    so both can be on at once
//  - heavy doesnt drop the block itself, it sets needsDrop and game does the drop
//    so scoring and switching turns stay in one place

export module heavy;
import <memory>;
import board;
import boarddecorator;

using namespace std;

export class Heavy : public BoardDecorator {
    public:

        // takes ownership of the board it makes heavy
        explicit Heavy(unique_ptr<Board> board);
        
        // normal move then pulls the block down HEAVYROWS if it was left/right
        MoveResult move(Direction dir, int multiplier) override;
}; // end Heavy class
