// abstract Board

export module board;
import <memory>;
import <vector>;
import block;
import view;

// We used enums because they are safer and improve readability.
export enum class Direction { Left,
                              Right,
                              Down };
export enum class Rotation { Clockwise,
                             CounterClockwise };

// Allows a movement or rotation method to return two pieces of into at once.
// This promotes low coupling: Board does not need to know about Game.
// This promotes high cohesion: Board focuses on movement and collision detection.
export struct MoveResult {
    bool moved = false;      // true if the block was succesfully moved or rotated
    bool needsDrop = false;  // true if the block must be automatically dropped because of Heavy
};

// Allows Board to return multiple pieces of info after dropping a block.
// This promotes low coupling and high cohesion.
// Board only reports what physically happened, while Player handles all score calculation.
export struct DropResult {
    int rowsCleared = 0;  // how many complete rows were cleared.

    // contains the generation levels of all the blocks that were completely removed.
    // This is used to calculate bonus points.
    std::vector<int> clearedBlockLevels;

    bool placed = false;  // true only for successful normal or penalty placements
};

// move or rotate consumes one complete command
// tryMoveDown is one downward move without sideeffects
export class Board {
   public:
    virtual ~Board() = default;

    // We make all these methods pure virtual to establish a common interface.
    // This allows Player to interact with any kind of board through polymorphism.
    //  --> Player doesn't know if its interacting with BasicBoard, Heavy, or Blind.
    // This helps low coupling.

    // Moves the block
    virtual MoveResult move(Direction dir, int multiplier) = 0;
    // Rotates the block
    virtual MoveResult rotate(Rotation dir, int multiplier) = 0;

    // Place the current block and clear rows
    virtual DropResult drop() = 0;
    // Clears completed rows and reports which blocks were fully removed so Player
    //  can calculate score.
    virtual DropResult clearRows() = 0;

    // Places a new active block at the starting position.
    // Returns false if the block cannot fit.
    virtual bool spawnBlock(std::unique_ptr<Block> block) = 0;

    // Replaces the current active block without affecting the next block.
    // This is used for Force and block replacement commands (e.g. for testing)
    // Returns false if the replacement block cannot fit at its starting position.
    virtual bool replaceCurrentBlock(std::unique_ptr<Block> block) = 0;

    // Drops the StarBlock for level 4
    virtual DropResult dropStar(std::unique_ptr<Block> block) = 0;

    // Try to move down one cell without triggering special effects.
    // This is used to apply both level3/4 heaviness and Heavy special action.
    // Returns true if the movement succeeds.
    virtual bool tryMoveDown() = 0;

    // Return a snapshot for display without exposing internal board state.
    virtual BoardView draw() const = 0;

    // Transfers ownership of the wrapped board to the caller.
    // BasicBoard returns nullptr because it wraps nothing.
    // This allows temporary decorators to be removed without losing the board state.
    // i.e. Player can unwrap decorators without knowing their concrete types.
    // This promotes low coupling and resilience to change!
    virtual std::unique_ptr<Board> releaseWrapped();
};
