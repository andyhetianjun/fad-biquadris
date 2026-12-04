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
    vector<Position> cells;
    char type;
    int generatedLevel;
    bool heavy;

   public:
    Block(char type, int generatedLevel, vector<Position> cells, bool heavy);
    virtual ~Block() = default;
    void rotateCW();
    void rotateCCW();

    vector<Position> rotatedCells(bool clockwise) const;

    char getType() const;
    int getGeneratedLevel() const;
    bool isHeavy() const;
    const std::vector<Position>& getCells() const;
};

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

export unique_ptr<Block> makeBlock(char type, int level);