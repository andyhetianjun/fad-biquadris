// manages the physical board state

export module basicboard;
import board;

export class BasicBoard : public Board {
    // make a class called LandedBlock
    struct LandedBlock {
        std::unique_ptr<Block> block;
        int remainingCells;
    };

    int grid[BoardHeight][BoardWidth] = {};
    std::unique_ptr<Block> currentBlock;
    Position currentPosition{0, SpawnY};
    int nextBlockId = 1;
    std::map<int, LandedBlock> landedBlocks;
    
    
    // todo: choose grid, block storage, current/next ownership, scoring interface.
    public:
    int clearRows();
    // todo: movement, rotation, collision, placement, drawing
}
