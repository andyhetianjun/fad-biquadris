export module graphicsdisplay;
import observer;
import view;
import xwindow;

export class GraphicsDisplay : public Observer {
    Xwindow window;
    GameView previous;
    bool hasPrevious = false;

   public:
    void notify(const GameView& view) override;
};
