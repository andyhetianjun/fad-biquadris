// Text display for the game

export module textdisplay;
import observer;
import view;

// Observer, prints both boards side by side to cout
export class TextDisplay : public Observer {
   public:
    void notify(const GameView& view) override;
};
