export module observer;
import view;

export class Observer {
    public:
    virtual ~Observer() = default;
    virtual void notify(const GameView& view) = 0;
};
