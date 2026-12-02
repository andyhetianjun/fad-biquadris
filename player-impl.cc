module player;
import <memory>;
import <string>;
import board;
import block;
import view;
import level;
import basicboard;
import levelfactory;

using namespace std;

Player::Player(int startLevel, const string& sequenceFile)
    : board{make_unique<BasicBoard>()}, level{makeLevel(startLevel, sequenceFile)}, sequenceFile{sequenceFile}, startLevel{startLevel} {}

int Player::getScore() const { return score; }

void Player::restart() {
    // todo
}

void Player::levelUp() {
    // todo
}

void Player::levelDown() {
    // todo
}

MoveResult Player::move(Direction dir, int multiplier) {
    // todo
}

MoveResult Player::rotate(Rotation dir, int multiplier) {
    // todo
}

TurnResult Player::drop() {
    // todo
}

bool Player::replaceCurrentBlock(char type) {
    // todo
}

void Player::applyBlind() {
    // todo
}

void Player::applyHeavy() {
    // todo
}

void Player::setRandom() {
    // todo
}

void Player::setNoRandom(const string& filename) {
    // todo
}

PlayerView Player::draw() const {
    // todo
}

void Player::addScore(const DropResult& result) {
    // todo
}

void Player::removeEffects() {
    // todo
}
