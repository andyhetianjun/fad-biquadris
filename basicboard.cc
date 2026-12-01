// manages the physical board state

export module basicboard;
import <memory>;
import <map>;
import <vector>;
import board;
import view;
import block;

export class BasicBoard : public Board {
    struct LandedBlock {
        std::unique_ptr<Block> block;
        int remainingCells;
    };

    int grid[BoardHeight][BoardWidth] = {};
    std::unique_ptr<Block> currentBlock;
    Position currentPosition{0, SpawnY};
    int nextBlockId = 1;
    std::map<int, LandedBlock> landedBlocks; // maps ints to Blocks
    bool canPlace(const std::vector<Position>& cells, Position anchor) const;

   public:
    MoveResult move(Direction dir, int multiplier) override;
    MoveResult rotate(Rotation dir, int multipler) override;
    DropResult drop() override;
    DropResult clearRows() override;

    bool spawnBlock(std::unique_ptr<Block> block) override;
    bool replaceCurrentBlock(std::unique_ptr<Block> block) override;

    DropResult dropStar(std::unique_ptr<Block> block) override;

    bool tryMoveDown() override;

    BoardView draw() const override;
};
