// Purpose: draws game in X11 Window

// design reasoning:
// - an observer, like textdisplay with game calls notifiying it
// - owns its xwindow. window opens and closes with diplay
// - saves previous so it only has to draw what was changed

export module graphicsdisplay;
import <string>;
import observer;
import view;
import xwindow;

using namespace std;

export class GraphicsDisplay : public Observer {
    // default private
    Xwindow window;
    GameView previous;         // what was on the screen
    bool hasPrevious = false;  // false until first full draw

    // draws one player's level/score, board and next block
    void drawPlayer(int p, const PlayerView& now, bool full);

    // draws one board cell
    // left is the x pixel where this player's board starts, (x, y) are board coordinates
    void drawCell(int left, int x, int y, char type);

    // clears  line of text and writes the new text in its place
    void drawLabel(int x, int baseline, const string& text);

   public:
    GraphicsDisplay();
    void notify(const GameView& view) override;
};
