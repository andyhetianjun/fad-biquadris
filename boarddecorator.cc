// boarddecorator is the abstract base for the special actions (blind and heavy)
//
// decorator pattern
//  - a decorator is a Board so player can keep it in the same unique_ptr<Board>
//  - a decorator has a Board (the one it wraps) and just forwards every call to it
//  - blind and heavy only override the one method they change
//      blind overrides draw() to hide part of the board
//      heavy overrides move() to pull the block down after left/right
//
// why decorators and not bool flags inside basicboard
//  - basicboard only worries about moving, collisions and clearing rows (high cohesion)
//  - player never checks which effects are on, it just calls board->move() etc (low coupling)
//  - new effect = new subclass, no changes to basicboard or player (resilience to change)
//  - effects can stack so a player can be blind and heavy at the same time
//  - removing an effect is just unwrapping it so the real board is never touched

export module boarddecorator;
import <memory>;
import board;
import block;
import view;

using namespace std;
export class BoardDecorator : public Board {
    protected:

        // decorator owns the board it wraps
        // unique_ptr frees it automatically (RAII) so no decorator needs its own dtor code
        // protected so blind and heavy can use it directly
        unique_ptr<Board> wrapped;

        // protected so only subclasses (blind, heavy) can make one
        // explicit so a unique_ptr<Board> cant turn into a decorator by accident
        explicit BoardDecorator(unique_ptr<Board> board);
    public:

        // pure virtual dtor makes this abstract even tho every other method has a default
        // still needs a body in the impl file since subclass dtors call it
        virtual ~BoardDecorator() = 0;

        // by default all of these just forward to the wrapped board
        MoveResult move(Direction dir, int multiplier) override;
        MoveResult rotate(Rotation dir, int multiplier) override;
        DropResult drop() override;
        DropResult clearRows() override;

        bool spawnBlock(unique_ptr<Block> block) override;
        bool replaceCurrentBlock(unique_ptr<Block> block) override;

        DropResult dropStar(unique_ptr<Block> block) override;

        bool tryMoveDown() override;

        BoardView draw() const override;
        
        // gives the wrapped board back to player and leaves this decorator empty
        // player uses this after the next drop to peel the effects off
        unique_ptr<Board> releaseWrapped() override;
}; // end BoardDecorator class
