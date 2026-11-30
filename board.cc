// abstract Board

export module board;
import <memory>;
import <vector>;
import block;
import view;

export enum class Direction { Left, Right, Down };
export enum class Rotation { Clockwise, CounterClockwise };

export struct MoveResult { 
    bool moved = false;
    bool needsDrop = false;
};

export struct DropResult {
    int rowsCleared = 0;
    std::vector<int> clearedBlockLevels;
    bool placed = false; // true only for successful normal or penalty placements
};

// move or rotate consumes one complete command
// tryMoveDown is one downward move without sideeffects
export class Board {
    public:
    virtual ~Board() = default;
    virtual MoveResult move(Direction dir, int multiplier) = 0;
    virtual MoveResult rotate(Rotation dir, int multiplier) = 0;
    virtual DropResult drop() = 0;
    virtual DropResult clearRows() = 0;
    
    bool tryMoveDown() = 0;
    
    virtual BoardView draw() const = 0;
}