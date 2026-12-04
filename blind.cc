// blind special action
// covers part of the opponents board with ? until their next drop
//
// design: decorator that only overrides draw()
//  - its only visual so the real board never changes
//  - moving, rotating, dropping all just forward to the wrapped board
//  - text and graphics display both get it for free since they only read draw()

export module blind;
import <memory>;
import board;
import view;
import boarddecorator;

using namespace std;

export class Blind : public BoardDecorator {
    public:
        // takes ownership of the board it covers
        explicit Blind(unique_ptr<Board> board);

        // wrapped boards picture but with the blind area as BLINDCELL
        BoardView draw() const override;
};// ends blind class
