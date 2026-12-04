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
import levelfactory;

using namespace std;

// default seed used when -seed not given
const int DEFAULTSEED = 123;

int main(int argc, char* argv[]) {
    // defaults when no options are given
    bool textOnly = false;
    int seed = DEFAULTSEED;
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
        }//end for 
    } catch (const exception&) {  // stoi failed, e.g. "-seed abc"
        cerr << "Invalid number in command-line options" << endl;
        return 1;
    } // end catch

    // if smaller then 0 or greater than 4 
    if (startLevel < MINLEVEL || startLevel > MAXLEVEL) {
        cerr << "Start level must be between 0 and 4" << endl;
        return 1;
    } // end if 

    srand(seed);

    // the Game constructor reads the sequence files, so a bad file throws here
    unique_ptr<Game> game;
    try {
        game = make_unique<Game>(startLevel, file1, file2);
    } //end try
    catch (const runtime_error& e) {
        cerr << e.what() << endl;
        return 1;
    } // end catch

    TextDisplay td;
    game->attach(td);

    // only open a window if -text was not given
    unique_ptr<GraphicsDisplay> gd;
    if (!textOnly) {
        gd = make_unique<GraphicsDisplay>();
        game->attach(*gd);
    }//end if 

    game->play();  // show the starting state

    CommandParser parser;
    parser.parse(cin, *game);
}// end main
