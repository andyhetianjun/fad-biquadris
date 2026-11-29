// declare Player and its independent board and level state
export module player;
import <memory>;
import board;
import level;

export class Player {
    std::unique_ptr<Board> board;
    std::unique_ptr<Level> level;
public:
    void levelUp();
    void levelDown();
};

