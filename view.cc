export module view;
import <vector>;
import block;

export const int BoardWidth = 11;
export const int BoardHeight = 18;
export const int SpawnY = 14;
export const int NUMPLAYERS = 2;  // since biquadris is a two player game

// the Grid uses [y][x], with y increasing upwards and (0,0) is the bottom-left corner
// Empty cells are spaces ' '
export struct BoardView {
    char cells[BoardHeight][BoardWidth];
    BoardView() {
        for (int y = 0; y < BoardHeight; ++y) {
            for (int x = 0; x < BoardWidth; ++x) {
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
    PlayerView players[2];
    int highScore = 0;
    int activePlayer = 0;
    bool gameOver = false;
    int winner = 0;
};
