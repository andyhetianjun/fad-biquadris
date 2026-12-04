// declare Player and its independent board and level state

// design reasoning 
// - player doesnt know anything aobut turns or opponent 
// - player owns its board, level, next block, so 
// - player talks to board and level through abstract so it works at every level 
// - blind or heavy wraps around board

export module player;
import <memory>;
import <string>;
import board;
import block;
import level;
import view;

using namespace std;

// changes on player's board is because of a drop
// we observe hat to see how to proceed
export struct TurnResult {
    DropResult ordinary; //player's own block
    DropResult penalty; // level 4 * block
    bool gameOver = false; // block cant be placed
};


export class Player {
    unique_ptr<Board> board; // can be wrapped in blind/heavy decorators 
    unique_ptr<Level> level; 
    unique_ptr<Block> nextBlock; // shown under board

    string sequenceFile; // for level 0 

    int startLevel; // for restart 
    int score = 0; 
    void addScore(const DropResult& result);
    void removeEffects();
    void setLevel(int number);

    public:

        // this would throw runtime_error if can't be read
        Player(int startLevel, const string& sequenceFile);

        // new board 
        void restart();

        // change levels 
        void levelUp();
        void levelDown();

        // commands
        MoveResult move(Direction dir, int multiplier);
        MoveResult rotate(Rotation dir, int multiplier);
        TurnResult drop();

        // testing commands 
        // false if new block does not fit 
        bool replaceCurrentBlock(char type);
        void applyBlind();
        void applyHeavy();

        void setRandom();
        void setNoRandom(const string& filename);

        int getScore() const;

        // potentially want to change this method name to getView()
        PlayerView draw() const;
};
