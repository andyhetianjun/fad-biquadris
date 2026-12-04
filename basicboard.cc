// BasicBoard manages the actual physical board state.

export module basicboard;
import <memory>;
import <map>;
import <vector>;
import board;
import view;
import block;

export class BasicBoard : public Board {
    // This class tracks how many cells remain from a particular block.
    // We need this because extra points are awarded when an entire block disappears.
    struct LandedBlock {
        std::unique_ptr<Block> block;
        int remainingCells;
    };

    int grid[BOARDROWS][BOARDCOLS] = {};  // Stores the IDs of landed blocks. 0 represents an empty cell.
    std::unique_ptr<Block> currentBlock;  // Owns the active, undropped block.
    Position currentPosition{0, SPAWNY};  // Stores the active block's bottom-left anchor position.

    int nextBlockId = 1;   // Assigns a unique ID to each newly landed block.
    std::map<int, LandedBlock> landedBlocks;  // Maps ints (IDs) to Blocks.

    // This checks whether a block can occupy a certain position without collisions
    //  or going outside the board.
    bool canPlace(const std::vector<Position>& cells, Position anchor) const;

   public:
    // Implement Board's PV methods
    MoveResult move(Direction dir, int multiplier) override;
    MoveResult rotate(Rotation dir, int multiplier) override;
    DropResult drop() override;
    DropResult clearRows() override;

    bool spawnBlock(std::unique_ptr<Block> block) override;
    bool replaceCurrentBlock(std::unique_ptr<Block> block) override;

    DropResult dropStar(std::unique_ptr<Block> block) override;

    bool tryMoveDown() override;

    BoardView draw() const override;
};
