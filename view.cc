export module view;
import <vector>;
import block;

//board dimensions
export const int BOARDCOLS = 11;
export const int BOARDROWS = 18;

// 3 extra rows above the 15 playable ones
export const int RESERVEROWS = 3 ;

// 18 rows. 15 playable ones, rows 0-14. 
// SPAWNY = 14 = 18 - 3 - 1
export const int SPAWNY = BOARDROWS - RESERVEROWS - 1;

// since biquadris is a two player game
export const int NUMPLAYERS = 2;  

// extra feature: ghost character marks where current block would land
export const char GHOSTCELL = '.';

export const char BLINDCELL='?';


// the Grid uses [y][x], with y increasing upwards and (0,0) is the bottom-left corner
// Empty cells are spaces ' '
export struct BoardView {
    char cells[BOARDROWS][BOARDCOLS];
    BoardView() {
        for (int y = 0; y < BOARDROWS; ++y) {
            for (int x = 0; x < BOARDCOLS; ++x) {
                cells[y][x] = ' ';
            }
        }
    }
};

export struct PlayerView {
    BoardView board;
    int level = 0;
    int score = 0;
    char nextType = ' ';
    std::vector<Position> nextCells;
};

export struct GameView {
    PlayerView players[NUMPLAYERS];
    int highScore = 0;
    int activePlayer = 0;
    bool gameOver = false;
    int winner = 0;
};
