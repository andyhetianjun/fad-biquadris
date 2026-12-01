export module textdisplay;
import observer;
import view;

export class TextDisplay : public Observer {
   public:
    void notify(const GameView& view) override;
};
