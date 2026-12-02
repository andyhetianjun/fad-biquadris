// declare Player and its independent board and level state
export module player;
import <memory>;
import <string>;
import board;
import block;
import level;
import view;

using namespace std;

export struct TurnResult {
    DropResult ordinary;
    DropResult penalty;
    bool gameOver = false;
};

export class Player {
    unique_ptr<Board> board;
    unique_ptr<Level> level;
    unique_ptr<Block> nextBlock;

    string sequenceFile;

    int startLevel;
    int score = 0;
    void addScore(const DropResult& result);
    void removeEffects();

   public:
    Player(int startLevel, const string& sequenceFile);

    void restart();
    void levelUp();
    void levelDown();

    MoveResult move(Direction dir, int multiplier);
    MoveResult rotate(Rotation dir, int multiplier);
    TurnResult drop();

    bool replaceCurrentBlock(char type);
    void applyBlind();
    void applyHeavy();

    void setRandom();
    void setNoRandom(const string& filename);

    int getScore() const;

    PlayerView draw() const;
};
