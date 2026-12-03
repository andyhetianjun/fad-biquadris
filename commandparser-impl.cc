module commandparser;
import <iostream>;
import <string>;
import <memory>;
import <fstream>;
import game;
import command;
import trie;

using namespace std;

CommandParser::CommandParser() {
    registerCommands();
}

void CommandParser::registerCommands() {
    // lowercase commands using map entry and trie entry
    commands["left"] = make_unique<MoveLeft>();
    trie.insert("left");

    commands["right"] = make_unique<MoveRight>();
    trie.insert("right");

    commands["down"] = make_unique<MoveDown>();
    trie.insert("down");

    commands["clockwise"] = make_unique<RotateCW>();
    trie.insert("clockwise");

    commands["counterclockwise"] = make_unique<RotateCCW>();
    trie.insert("counterclockwise");

    commands["drop"] = make_unique<Drop>();
    trie.insert("drop");

    commands["levelup"] = make_unique<LevelUp>();
    trie.insert("levelup");

    commands["leveldown"] = make_unique<LevelDown>();
    trie.insert("leveldown");

    commands["random"] = make_unique<Random>();
    trie.insert("random");

    commands["norandom"] = make_unique<NoRandom>();
    trie.insert("norandom");

    commands["restart"] = make_unique<Restart>();
    trie.insert("restart");

    // sequence, do the trie only becuase the parser handles sequence by itself (note, circular dependency)
    trie.insert("sequence");

    // block letters, only do the map with no trie because trie can't handle uppercase
    commands["I"] = make_unique<ReplaceBlock>();
    commands["J"] = make_unique<ReplaceBlock>();
    commands["L"] = make_unique<ReplaceBlock>();
    commands["O"] = make_unique<ReplaceBlock>();
    commands["S"] = make_unique<ReplaceBlock>();
    commands["Z"] = make_unique<ReplaceBlock>();
    commands["T"] = make_unique<ReplaceBlock>();
}

// returns the full command name, or "" if unknown/ambiguous
string CommandParser::resolve(const string& token) const {
    // exact match first
    if (commands.count(token) || token == "sequence") {
        return token;
    }

    // trie only handles a-z
    if (token.empty()) return "";
    for (char c : token) {
        if (c < 'a' || c > 'z') return "";
    }

    // unique prefix
    if (trie.getNumWords(token) == 1) {
        return trie.find(token);
    }

    return "";
}

void CommandParser::parse(istream& in, Game& game) {
    //todod
}
