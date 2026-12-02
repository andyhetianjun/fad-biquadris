export module blind;
import <memory>;
import board;
import view;
import boarddecorator;

export class Blind : public BoardDecorator {
   public:
    explicit Blind(std::unique_ptr<Board> board);
    BoardView draw() const override;
};
