// reads command-line options, sets up the game and displays, then hands input to the parser

import <iostream>;
import <string>;
import <cstdlib>;
import <memory>;
import <stdexcept>;
import game;
import graphicsdisplay;
import textdisplay;
import commandparser;

using namespace std;

int main(int argc, char* argv[]) {
    // defaults when no options are given
    bool textOnly = false;
    int seed = 123;
    string file1 = "sequence1.txt";
    string file2 = "sequence2.txt";
    int startLevel = 0;

    // command-line options
    try {
        for (int i = 1; i < argc; ++i) {
            string arg = argv[i];
            bool hasNext = i + 1 < argc;

            if (arg == "-text") {
                textOnly = true;
            } else if (arg == "-seed" && hasNext) {
                seed = stoi(argv[++i]);
            } else if (arg == "-scriptfile1" && hasNext) {
                file1 = argv[++i];
            } else if (arg == "-scriptfile2" && hasNext) {
                file2 = argv[++i];
            } else if (arg == "-startlevel" && hasNext) {
                startLevel = stoi(argv[++i]);
            } else {
                cerr << "Unknown or incomplete option: " << arg << endl;
                return 1;
            }
        }
    } catch (const exception&) {  // stoi failed, e.g. "-seed abc"
        cerr << "Invalid number in command-line options" << endl;
        return 1;
    }

    if (startLevel < 0 || startLevel > 4) {
        cerr << "Start level must be between 0 and 4" << endl;
        return 1;
    }

    srand(seed);

    // the Game constructor reads the sequence files, so a bad file throws here
    unique_ptr<Game> game;
    try {
        game = make_unique<Game>(startLevel, file1, file2);
    } catch (const runtime_error& e) {
        cerr << e.what() << endl;
        return 1;
    }

    TextDisplay td;
    game->attach(td);

    // only open a window if -text was not given
    unique_ptr<GraphicsDisplay> gd;
    if (!textOnly) {
        gd = make_unique<GraphicsDisplay>();
        game->attach(*gd);
    }

    game->play();  // show the starting state

    CommandParser parser;
    parser.parse(cin, *game);
}
