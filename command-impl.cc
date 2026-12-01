// implement behavior of individual commands

module command;
import <string>;
import <iostream>;
import game;
import board;

using namespace std;

void MoveLeft::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void MoveRight::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void MoveDown::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void RotateCW::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void RotateCCW::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void Drop::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void LevelUp::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void LevelDown::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void Random::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void NoRandom::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void ReplaceBlock::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
void Restart::execute(Game& game, int multiplier, const string argument, istream& in) override {
    // todo
}
