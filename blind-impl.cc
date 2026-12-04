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
const int BLINDFIRSTROW = 3;
const int BLINDLASTROW = 12;
const int BLINDFIRSTCOL = 3;
const int BLINDLASTCOL = 9;

// ctor
Blind::Blind(unique_ptr<Board> board) : BoardDecorator{std::move(board)} {}


BoardView Blind::draw() const {

    //starts from what the board already looks like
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
