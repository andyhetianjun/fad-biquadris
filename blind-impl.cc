module blind;
import <memory>;
import <utility>;
import board;
import view;
import boarddecorator;

using namespace std;

// rows 3-12 and columns 3-9 are covered
// rows are counted down from top playable row
// cols from left, starting at 1
// named so the area only has to change in one spot
const int BLINDFIRSTROW = 3;
const int BLINDLASTROW = 12;
const int BLINDFIRSTCOL = 3;
const int BLINDLASTCOL = 9;

// ctor just gives the board to boarddecorator which owns it
Blind::Blind(unique_ptr<Board> board) : BoardDecorator{std::move(board)} {}

// blind changes what the board looks like not whats on it
// draw() gives back a copy (BoardView) so writing ? here never touches the real cells
BoardView Blind::draw() const {

    //starts from what the board already looks like
    // also keeps any effect underneath like if blind is wrapping heavy
    BoardView result = wrapped->draw();

    // goes through the rows and columns in blind area
    for (int row = BLINDFIRSTROW; row <= BLINDLASTROW; ++row) {

        // row 1 = top playable row (y = SPAWNY = 14)
        // each row further down is just one y lower with row 3, y =12, and row 12, y =3
        int y = SPAWNY - (row - 1);
        for (int col = BLINDFIRSTCOL; col<= BLINDLASTCOL; ++col) {
            
            // columns start at 1, but x starts at 0 
            int x = col - 1;

            //makes cell = ?
            result.cells[y][x] = BLINDCELL;
        }// end inner for loop
    } // end outer for loop
    return result;
} // end draw 
