export module heavy;
import <memory>;
import board;
import boarddecorator;

export class Heavy : public BoardDecorator {
    public:
    explicit Heavy(std::unique_ptr<Board> board);
    MoveResult move(Direction dir, int multiplier) override;
};
