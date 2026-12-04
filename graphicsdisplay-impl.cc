// graphically draws both players side by side.

module graphicsdisplay;
import <string>;
import view;
import xwindow;

using namespace std;

const int CELL = 20;                      // one board square is CELL x CELL pixels
const int MARGIN = 20;                    // space around the edges
const int LINE = 15;                      // height of one line of text
const int BOARD_TOP = MARGIN + 4 * LINE;  // below 4 lines of text
const int BOARD_BOTTOM = BOARD_TOP + BOARDROWS * CELL;
const int PLAYER_WIDTH = BOARDCOLS * CELL + 2 * MARGIN;  // one player's half
const int WINDOW_WIDTH = NUMPLAYERS * PLAYER_WIDTH;
const int WINDOW_HEIGHT = BOARD_BOTTOM + 2 * LINE + 2 * CELL + MARGIN;

// ghost cell is a small square in the middle
const int GHOST_INSET = CELL /3;  

// each block type gets its own colour; * is brown (spec)
int colourFor(char type) {
    switch (type) {
        case 'I':
            return Xwindow::Cyan;
        case 'J':
            return Xwindow::Blue;
        case 'L':
            return Xwindow::Orange;
        case 'O':
            return Xwindow::Yellow;
        case 'S':
            return Xwindow::Green;
        case 'Z':
            return Xwindow::Red;
        case 'T':
            return Xwindow::Magenta;
        case '*':
            return Xwindow::Brown;
        case BLINDCELL:
            return Xwindow::Black;  // blind
        default:
            return Xwindow::White;  // empty
    }
}

// Draw one individual board cell
void GraphicsDisplay::drawCell(int left, int x, int y, char type) {
    int px = left + x * CELL;
    int py = BOARD_BOTTOM - (y + 1) * CELL;

    window.fillRectangle(px, py, CELL - 1, CELL - 1, colourFor(type));

    // ghost- empty cell with a small dark square, like the '.' in text
    if (type == GHOSTCELL) {
        window.fillRectangle(px + GHOST_INSET,py + GHOST_INSET, CELL - 1 - 2*  GHOST_INSET, CELL - 1 - 2 * GHOST_INSET,Xwindow::Black);
    }
}

// Erase the old label and draw the updated label
void GraphicsDisplay::drawLabel(int x, int baseline, const string& text) {
    int width;

    // status line at the top spans the whole window.
    if (baseline == MARGIN) {
        width = WINDOW_WIDTH - x;
    } else {
        width = BOARDCOLS * CELL;
    }

    window.fillRectangle(x, baseline - LINE + 3,
                         width, LINE, Xwindow::White);

    window.drawString(x, baseline, text);
}

// Draw one player's side
void GraphicsDisplay::drawPlayer(int p, const PlayerView& now, bool full) {
    const PlayerView& old = previous.players[p];
    int left = MARGIN + p * PLAYER_WIDTH;

    // Redraw level only if it changed.
    if (full || now.level != old.level) {
        drawLabel(left, MARGIN + 2 * LINE, "Level: " + to_string(now.level));
    }

    // Redraw score only if it changed.
    if (full || now.score != old.score) {
        drawLabel(left, MARGIN + 3 * LINE, "Score: " + to_string(now.score));
    }

    // Compare each board cell with its previous state.
    for (int y = 0; y < BOARDROWS; ++y) {
        for (int x = 0; x < BOARDCOLS; ++x) {
            char type = now.board.cells[y][x];

            if (full ? type != ' ' : type != old.board.cells[y][x]) {
                drawCell(left, x, y, type);
            }
        }
    }

    // Static elements only need to be drawn initially.
    if (full) {
        window.fillRectangle(left, BOARD_BOTTOM, BOARDCOLS * CELL, 2, Xwindow::Black);

        window.drawString(left, BOARD_BOTTOM + 2 * LINE, "Next:");
    }

    // Redraw the next block only if its type changed.
    if (full || now.nextType != old.nextType) {
        int nextBottom = BOARD_BOTTOM + 2 * LINE + 2 * CELL + LINE / 2;

        // Erase the old next-block preview.
        if (!full) {
            window.fillRectangle(left, nextBottom - 2 * CELL, 4 * CELL, 2 * CELL, Xwindow::White);
        }

        // Draw the new next block.
        for (const auto& cell : now.nextCells) {
            int px = left + cell.x * CELL;
            int py = nextBottom - (cell.y + 1) * CELL;

            window.fillRectangle(px, py, CELL - 1, CELL - 1, colourFor(now.nextType));
        }
    }
}

// opens a window
GraphicsDisplay::GraphicsDisplay() : window{WINDOW_WIDTH, WINDOW_HEIGHT} {}

// Redraws only the parts of the display that have changed
void GraphicsDisplay::notify(const GameView& view) {
    bool full = !hasPrevious;

    // Clear the entire window only on the first draw.
    if (full) {
        window.fillRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, Xwindow::White);
    }

    // Redraw status only if relevant information changed.
    if (full || view.highScore != previous.highScore || view.activePlayer != previous.activePlayer || view.gameOver != previous.gameOver || view.winner != previous.winner) {
        string status = "High Score: " + to_string(view.highScore);

        if (!view.gameOver) {
            status += "   Active Player: " + to_string(view.activePlayer + 1);

        } else if (view.winner != 0) {
            status += "   Player " + to_string(view.winner) + " wins :) Type restart";

        } else {
            status += "   Game over. Type restart";
        }

        drawLabel(MARGIN, MARGIN, status);
    }

    // Update both players' displays.
    for (int p = 0; p < NUMPLAYERS; ++p) {
        drawPlayer(p, view.players[p], full);
    }

    // Send pending drawing requests to X11
    window.flush();

    // Save the current state for the next notification.
    previous = view;
    hasPrevious = true;
}
