// commandparser-impl.cc implements command parsing, including multipliers, prefix matching and sequence files.

module commandparser;
import <iostream>;
import <string>;
import <memory>;
import <fstream>;
import <stdexcept>;
import game;
import command;
import trie;

using namespace std;
//caps large multipliers to prevent overflow
const int MAXMULTIPLIER=1000;

CommandParser::CommandParser() {
    registerCommands();
} // ends CommandParser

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

    // ghost
    commands["ghost"] = make_unique<ToggleGhost>();
    trie.insert("ghost");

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
}// ends registerComamnds

// returns the full command name, or "" if unknown/ambiguous
string CommandParser::resolve(const string& token) const {
    // exact match first
    if (commands.count(token) || token == "sequence") {
        return token;
    }//ends if

    // trie only handles a-z
    if (token.empty()) return "";

    for (char c : token) {
        if (c < 'a' || c > 'z') return "";
    }//ends for

    // unique prefix
    if (trie.getNumWords(token) == 1) {
        return trie.find(token);
    } // ends if

    return "";
}//ends resolve

// runs commands from in until EOF (cin or a sequence file)
void CommandParser::parse(istream &in, Game &game) {
    string token;

    while (in >> token) {
        // leading number is the multiplier
        size_t i = 0;
        int multiplier = 1;
        if (i < token.size() && token[i] >= '0' && token[i] <= '9') {
            multiplier = 0;
            while (i < token.size() && token[i] >= '0' && token[i] <= '9') {
                multiplier = multiplier * 10 + (token[i] - '0');
                if (multiplier > MAXMULTIPLIER) multiplier = MAXMULTIPLIER;  // caps huge numbers
                ++i;
            }//ends while
        }// ends if
        string name = token.substr(i);

        string cmd = resolve(name);
        if (cmd == "") {
            cout << "Invalid command: " << token << endl;
            continue;
        } // ends if

        // only restart after game over
        if (game.isGameOver() && cmd != "restart") {
            cout << "Game over. Enter restart to play again." << endl;
            continue;
        }//ends if 

        if (cmd == "sequence") {
            string filename;
            if (!(in >> filename)) break;

            // run the file multiplier times (0sequence does nothing)
            for (int r = 0; r < multiplier; ++r) {
                ifstream file{filename};
                if (!file) {
                    cout << "Could not open " << filename << endl;
                    break;
                } // ends if 

                parse(file, game);
            } // ends for

            continue;
        }//ends if 

        string argument;
        if (cmd == "norandom") {
            if (!(in >> argument)) break;
        } // ends if
        else if (cmd.size() == 1) {
            argument = cmd;
        } // ends elif

        // e.g. norandom with a missing file: print the error and keep playing
        try {
            commands[cmd]->execute(game, multiplier, argument, in);
        } // ends try
        catch (const runtime_error &e) {
            cout << e.what() << endl;
        } // ends catch

        // redraw once per command
        game.notifyObservers();
    }// ends while
} //ends parse
