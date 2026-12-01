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
    TrieNode trie;
    map<string, unique_ptr<Command>> commands;
    void registerCommands();
    string resolve(const string& token) const;

    public:
    CommandParser();

    // Parse until EOF.
    // Reuse this command to execute commands from sequence files.
    void parse(istream& in, Game& game);
};
