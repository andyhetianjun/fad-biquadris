// implement behavior of individual commands
// each command calls one Game method. The parser will redraw once, after a command has finished

module command;
import <string>;
import <iostream>;
import game;
import board;

using namespace std;


// pass the multiplier so that heaviness applies once within a command
void MoveLeft::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.move(Direction::Left, multiplier, in);
}
void MoveRight::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.move(Direction::Right, multiplier,in);
}
void MoveDown::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.move(Direction::Down, multiplier, in);
}
void RotateCW::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.rotate(Rotation::Clockwise, multiplier, in);
}
void RotateCCW::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.rotate(Rotation::CounterClockwise, multiplier, in);
}
void Drop::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.drop(multiplier, in);
}
void LevelUp::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.levelUp(multiplier);
}
void LevelDown::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.levelDown(multiplier);
}

// ingore multiplier
void Random::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.setRandom();
}

// ignore mutliplier, pass filename for argument
void NoRandom::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.setNoRandom(argument);
}

// access first char of the argument string; 0I does nothing
void ReplaceBlock::execute(Game& game, int multiplier, const string argument, istream& in) {
    if (multiplier <= 0) return;
    game.replaceCurrentBlock(argument[0]);
}

// ignore multiplier
void Restart::execute(Game& game, int multiplier, const string argument, istream& in) {
    game.restart();
}

// ignore multiplier: turns the ghost on or off
void ToggleGhost::execute(Game &game, int multiplier, const string argument, istream &in) {
    game.toggleGhost();
}
