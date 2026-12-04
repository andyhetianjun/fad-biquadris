// Read commands and run them on the game

export module commandparser;
import <iostream>;
import <map>;
import <memory>;
import <string>;
import command;
import trie;
import game;

using namespace std;

export class CommandParser {
    TrieNode trie;                              // command names, for prefix matching
    map<string, unique_ptr<Command>> commands;  // full command name -> its Command object

    // fills commands and trie, called by the constructor
    void registerCommands();

    // return the full command name - or "" if it's unknown or ambiguous
    string resolve(const string& token) const;

    public:
    CommandParser();

    // Parse until EOF.
    // Reuse this command to execute commands from sequence files.
    void parse(istream& in, Game& game);
};
