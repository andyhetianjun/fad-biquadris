// implement block shapes, rotation, shared block behavior

module block;
import <vector>;
import <memory>;
import <stdexcept>;
import <utility>;

// Coordinates will be normalized to the lower-left corner of the grid.

Block::Block(char type, int generatedLevel, std::vector<Position> cells, bool heavy)
    : cells{std::move(cells)}, type{type}, generatedLevel{generatedLevel}, heavy{heavy} {}

char Block::getType() const { return type; }

int Block::getGeneratedLevel() const { return generatedLevel; }

bool Block::isHeavy() const { return heavy; }

const std::vector<Position> &Block::getCells() const { return cells; }


std::vector<Position> Block::rotatedCells(bool clockwise) const {
    int width = 0;
    int height = 0;

    // Determine the dimensions of the block's bounding rectangle
    // (Coordinates are 0-based. Dimensions are 1-based)
    for (const Position& cell : cells) {
        if (cell.x + 1 > width) width = cell.x + 1;
        if (cell.y + 1 > height) height = cell.y + 1;
    }

    std::vector<Position> result;

    // Rotate each cell by 90 degrees while preserving the bottom-left corner
    //  of the bounding rectangle.
    for (const Position& cell : cells) {
        if (clockwise) {
            result.push_back({cell.y, width - 1 - cell.x});
        } else {
            result.push_back({height - 1 - cell.y, cell.x});
        }
    }

    return result;
}

void Block::rotateCW() {
    cells = rotatedCells(true);
}

void Block::rotateCCW(){
    cells = rotatedCells(false);
}

// cell positions are normalized to the bottom-left corner ((0,0) is the bottom left)
IBlock::IBlock(int level) : Block{'I', level, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}, level >= 3} {}
JBlock::JBlock(int level) : Block{'J', level, {{0, 0}, {1, 0}, {2, 0}, {0, 1}}, level >= 3} {}
LBlock::LBlock(int level) : Block{'L', level, {{0, 0}, {1, 0}, {2, 0}, {2, 1}}, level >= 3} {}
OBlock::OBlock(int level) : Block{'O', level, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}, level >= 3} {}
SBlock::SBlock(int level) : Block{'S', level, {{0, 0}, {1, 0}, {1, 1}, {2, 1}}, level >= 3} {}
ZBlock::ZBlock(int level) : Block{'Z', level, {{1, 0}, {2, 0}, {0, 1}, {1, 1}}, level >= 3} {}
TBlock::TBlock(int level) : Block{'T', level, {{1, 0}, {0, 1}, {1, 1}, {2, 1}}, level >= 3} {}
StarBlock::StarBlock(int level) : Block{'*', level, {{0, 0}}, false} {}

std::unique_ptr<Block> makeBlock(char type, int level) {
    switch (type) {
        case 'I': return std::make_unique<IBlock>(level);
        case 'J': return std::make_unique<JBlock>(level);
        case 'L': return std::make_unique<LBlock>(level);
        case 'O': return std::make_unique<OBlock>(level);
        case 'S': return std::make_unique<SBlock>(level);
        case 'Z': return std::make_unique<ZBlock>(level);
        case 'T': return std::make_unique<TBlock>(level);
        case '*': return std::make_unique<StarBlock>(level);
        default: throw std::invalid_argument("Unknown block");
    }
}
