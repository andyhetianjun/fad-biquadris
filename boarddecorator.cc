export module boarddecorator;
import <memory>;
import board;
import block;
import view;

export class BoardDecorator : public Board {
   protected:
    std::unique_ptr<Board> wrapped;
    explicit BoardDecorator(std::unique_ptr<Board> board);

   public:
    virtual ~BoardDecorator() = 0;
    MoveResult move(Direction dir, int multiplier) override;
    MoveResult rotate(Rotation dir, int multiplier) override;
    DropResult drop() override;
    DropResult clearRows() override;

    bool spawnBlock(std::unique_ptr<Block> block) override;
    bool replaceCurrentBlock(std::unique_ptr<Block> block) override;

    DropResult dropStar(std::unique_ptr<Block> block) override;

    bool tryMoveDown() override;

    BoardView draw() const override;
    
    std::unique_ptr<Board> releaseWrapped() override;
};