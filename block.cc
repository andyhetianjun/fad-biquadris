// declare Block and the 7 subblocks and the Starblock

export module block;
import <vector>;
import <memory>;

using namespace std;

// Coordinates will be normalized to the lower-left corner of the grid.
export struct Position {
    int x;
    int y;
};

export class Block {
    vector<Position> cells;  // use vector because not every block is the same number of cells. 
                             // vector allows easy add/removal/storage of cells
    char type;
    int generatedLevel;
    bool heavy;

   public:
    Block(char type, int generatedLevel, vector<Position> cells, bool heavy);
    virtual ~Block() = default;

    // Rotate the cell clockwise
    void rotateCW();
    // Rotate the cell counterclockwise
    void rotateCCW();

    // rotatedCells simply calculates the rotated shape.
    // It allows BasicBoard to check potential collisions.
    vector<Position> rotatedCells(bool clockwise) const;

    char getType() const;
    int getGeneratedLevel() const;
    bool isHeavy() const;

    const std::vector<Position>& getCells() const;  // returns the block's cell coordinates.
};

// All subblocks inherit from Block
export class IBlock : public Block {
   public:
    explicit IBlock(int level);
};

export class JBlock : public Block {
   public:
    explicit JBlock(int level);
};

export class LBlock : public Block {
   public:
    explicit LBlock(int level);
};

export class OBlock : public Block {
   public:
    explicit OBlock(int level);
};

export class SBlock : public Block {
   public:
    explicit SBlock(int level);
};

export class ZBlock : public Block {
   public:
    explicit ZBlock(int level);
};

export class TBlock : public Block {
   public:
    explicit TBlock(int level);
};

export class StarBlock : public Block {
   public:
    explicit StarBlock(int level);
};

// make a block. The client only needs to give a type and level.
// Reduces coupling by hiding concrete block construction from clients.
// If we were to add a new block, we can just update this factory without changing existing callers.
export unique_ptr<Block> makeBlock(char type, int level);
