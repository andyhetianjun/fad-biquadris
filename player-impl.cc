module player;
import <memory>;
import <string>;
import <stdexcept>;
import <utility>;
import board;
import block;
import view;
import level;
import basicboard;
import levelfactory;
import blind;
import heavy;

using namespace std;

// privates

// adds points for rows and and whole blocks that one drop cleared 
void Player::addScore(const DropResult &result) {
    // clear rows formula = (cur level + rows cleared)^2
    if (result.rowsCleared > 0 ) { 
        int points = level->getNumber() + result.rowsCleared;
        score += points * points; 
    }
    //we need to calculate from which level it was generated at 
    // formula is (level generated at + 1 )^2
    for (int generatedLevel: result.clearedBlockLevels) {
        score += (generatedLevel + 1) * (generatedLevel + 1);
    }
} // end addScore

// peels off every blind/heavy wrapper, leaving the plain board 
void Player::removeEffects() {
    // each decorator hands back the board it wraps
    unique_ptr <Board> inner = board->releaseWrapped();
    while (inner) {
        board = std::move(inner);
        inner = board->releaseWrapped();
    } 
} // end removeEffects

// switches to given level. only 0-4 
void Player::setLevel(int number) {

    // global const to prevent magic numbers 
    if (number < MINLEVEL || number > MAXLEVEL){
        return;
    }
    
    // builds new level first, replace old one
    // if its a bad sequence file, the player keeps the old level unchanged
    try { 
        level = makeLevel(number, sequenceFile);
    } catch (runtime_error &) { 
    }
} // end setLevel

// publics

// stores starting settings, starts up fresh game
Player::Player(int startLevel, const string &sequenceFile) : sequenceFile{sequenceFile}, startLevel{startLevel} {
    restart(); 
} // end ctor

// new empty board, with starting level, score of 0, and has first and next blocks ready
void Player::restart() {
    // assigning a new unique_ptr to free old board and level automatically 
    board = make_unique <BasicBoard>();
    level = makeLevel(startLevel, sequenceFile);
    score = 0;

    //always fits an empty board
    board->spawnBlock(level->createBlock());
    nextBlock = level->createBlock();
} // end restart

// goes up one level (doesnt effect if at level 4)
void Player::levelUp() {
    setLevel(level->getNumber() + 1); 
} //end levelUp

// goes down one level (doesnt effect if at level 0)
void Player::levelDown() {
    setLevel(level->getNumber() - 1);
} //end levelDown

// moves current block left, right, or down
// board has the rules
MoveResult Player::move(Direction dir, int multiplier) {
    return board->move(dir, multiplier); 
} // end move

// rotates current block 
// board handles if it fits 
MoveResult Player::rotate(Rotation dir, int multiplier) {
    return board->rotate(dir, multiplier);
} // end rotate

// places block, handles score, and level 4 star, ends effects, and next block
TurnResult Player::drop() {
    TurnResult result; 
    result.ordinary = board->drop();
    addScore(result.ordinary);

    // level 4 hook. levels 0-3 always answer false. 
    if (level->onDrop(result.ordinary.rowsCleared)) {
        result.penalty=board->dropStar(makeBlock('*', level->getNumber()));
        addScore(result.penalty);
        level->onPenaltyCleared(result.penalty.rowsCleared);

        // if col 5 is filled to the top, star has no place to go
        if (!result.penalty.placed) {
            result.gameOver = true;
            return result;
        }
    }
    removeEffects(); // blind or heavy ends when player drops

    //std::move hands ownership of the next block to the board
    // nextBlock is empty until we create a new one
    if (!board->spawnBlock(std::move(nextBlock))){
        result.gameOver = true;
    }
    nextBlock = level->createBlock();
    return result; 
} // end drop

// swaps current block for given type
bool Player::replaceCurrentBlock(char type) {
    return board->replaceCurrentBlock(makeBlock(type, level->getNumber()));
} // end replaceCurrentBlock

// wraps board in Blind until next drop
void Player::applyBlind() {
    board = make_unique <Blind> (std::move(board)); 
} //end applyBlind

// wraps board in Heavy until next drop
void Player::applyHeavy() {
    board = make_unique <Heavy> (std::move(board)); 
} // end applyHeavy

// for levels 3-4 tells level to go back to random blocks 
void Player::setRandom() {
    level->setRandom();
} // end setRandom

// for levels 3-4 tells level to go back to reading blocks from a file
void Player::setNoRandom(const string& filename) {
    level->setNoRandom(filename);
} // end setNoRandom

// returns current score 
int Player::getScore() const { 
    return score; 
} // end getScore

// takes current state and displays it 
PlayerView Player::draw() const {
    PlayerView view; 
    view.board = board->draw();
    view.level = level->getNumber();
    view.score = score;
    view.nextCells = nextBlock->getCells();
    view.nextType = nextBlock->getType();
    return view;
}// end draw
