// abstract Command class
// concrete command subclasses

export module command;
import <string>;
import <iostream>;
import game;

using namespace std;

export class Command {
    public:
    virtual ~Command() = default;

    // multiplier: how many times to repeat
    // argument: extra text
    // in: input stream - used if a special action needs to be read after a drop
    virtual void execute(Game& game, int multiplier, const string argument, istream& in) = 0;
};

export class MoveLeft : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class MoveRight : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class MoveDown : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class RotateCW : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class RotateCCW : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class Drop : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class LevelUp : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class LevelDown : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class Random : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class NoRandom : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class ReplaceBlock : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};

export class Restart : public Command {
    public:
    void execute(Game& game, int multiplier, const string argument, istream& in) override;
};


// toggles the ghost block our extra 
export class ToggleGhost :public Command {
    public:
        void execute(Game &game, int multiplier, const string argument, istream &in ) override;
};
