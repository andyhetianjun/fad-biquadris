// view contains snapshots of the game state used by displays.
// Separates display logic from game logic to reduce coupling.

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


// the Grid uses [y][x], with y increasing upwards and (0,0) is the bottom-left corner.
// Empty cells are spaces ' '
// Initialized with all empty spaces.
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

// PlayerView includes the player's board, as well as their stats
export struct PlayerView {
    BoardView board;  // PlayerView OWNS-A BoardView
    int level = 0;
    int score = 0;
    char nextType = ' ';

    // For displaying the player's next block.
    // The displays can draw the next block without needing to access the actual
    //   Block or Player objects. This helps reduce coupling. 
    std::vector<Position> nextCells;
};

// GameView includes a view of the entire game.
export struct GameView {
    PlayerView players[NUMPLAYERS];  // GameView OWNS-A two PlayerViews
    int highScore = 0;
    int activePlayer = 0;
    bool gameOver = false;
    int winner = 0;
};
