// graphically draws both players side by side.

module graphicsdisplay;
import <string>;
import view;
import xwindow;

using namespace std;
const int CELL = 20; // one board square is CELL x CELL pixels
const int MARGIN = 20; // space around the edges
const int LINE = 15; // height of one line of text
const int BOARD_TOP = MARGIN + 4 * LINE;// below 4 lines of text
const int BOARD_BOTTOM = BOARD_TOP + BoardHeight * CELL;  
const int PLAYER_WIDTH = BoardWidth * CELL + 2 * MARGIN; // one player's half
const int WINDOW_WIDTH = 2 * PLAYER_WIDTH;
const int WINDOW_HEIGHT = BOARD_BOTTOM + 2 * LINE + 2 * CELL + MARGIN;

// each block type gets its own colour; * is brown (spec)
int colourFor(char type) {
    switch (type) {
        case 'I': return Xwindow::Cyan;
        case 'J': return Xwindow::Blue;
        case 'L': return Xwindow::Orange;
        case 'O': return Xwindow::Yellow;
        case 'S': return Xwindow::Green;
        case 'Z': return Xwindow::Red;
        case 'T': return Xwindow::Magenta;
        case '*': return Xwindow::Brown;
        case '?': return Xwindow::Black;  // blind
        default: return Xwindow::White;   // empty
    }
}
// opens a window
GraphicsDisplay::GraphicsDisplay() : window{WINDOW_WIDTH, WINDOW_HEIGHT} {}

// erases the window and redraws
void GraphicsDisplay::notify(const GameView &view) {
    window.fillRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT,Xwindow::White);

    // top line: high score and whose turn
    string status = "High Score: " +to_string(view.highScore) ;
    if (!view.gameOver ) {
        status +=  "   Active Player: " + to_string(view.activePlayer + 1);
    } else if (view.winner != 0) {
        status += "   Player " + to_string(view.winner) + " wins :) Type ""restart""";
    }
    window.drawString(MARGIN, MARGIN, status);

    for (int p = 0; p < NUMPLAYERS; ++p) {
        const PlayerView &player = view.players[p];
        int left = MARGIN + p * PLAYER_WIDTH;  // player 2 is one half further right

        window.drawString(left, MARGIN + 2 * LINE, "Level: " + to_string(player.level));
        window.drawString(left, MARGIN + 3 * LINE, "Score: " + to_string(player.score));

        // reminder board, row 0 is at the bottom, but pixel y = 0 is at the top
        for (int y = 0; y < BoardHeight; ++y) {
            for (int x = 0; x < BoardWidth; ++x) {
                int px = left + x * CELL;
                int py = BOARD_BOTTOM - (y + 1) * CELL;
                window.fillRectangle(px, py, CELL - 1, CELL - 1, colourFor(player.board.cells[y][x]));
            }
        }
        // just for convienience, line under the board so its edge is visible
        window.fillRectangle(left, BOARD_BOTTOM, BoardWidth * CELL, 2, Xwindow::Black);

        // next block, drawn the same way in a 2-row area
        window.drawString(left, BOARD_BOTTOM + 2 * LINE, "Next:");
        int nextBottom = BOARD_BOTTOM + 2 * LINE + 2 * CELL + LINE / 2;
        for (const Position &cell: player.nextCells) {
            int px = left + cell.x * CELL;
            int py = nextBottom - (cell.y + 1)* CELL;
            window.fillRectangle(px, py, CELL - 1, CELL - 1, colourFor(player.nextType));
        }
    }
}
