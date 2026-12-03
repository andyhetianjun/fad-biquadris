// Temporary main for testing Player

import <iostream>;
import <string>;
import <cstdlib>;
import board;
import game;
import graphicsdisplay;
import textdisplay;

using namespace std;

// test everything up to now: added textDisplay
int main() {
    srand(123);

    int startLevel;

    cout << "Choose starting level (0-4): ";

    if (!(cin >> startLevel) || startLevel < 0 || startLevel > 4) {
        cout << "Invalid level" << endl;
        return 1;
    }

    // Text Display replaces previous printPlayer and printGame
    TextDisplay td;
    GraphicsDisplay gd;

    Game game{startLevel, "sequence1.txt", "sequence2.txt"};

    game.attach(td);  // attach TextDisplay as an observer
    game.attach(gd);  // attach graphicDisplay as an observer
    game.play();      // calls notifyObservers, which display the initial game through TextDisplay (graphicDisplay not implemented yet)

    string cmd;

    while (cin >> cmd) {
        // only allow restart or quit after the game ends
        if (game.isGameOver() && cmd != "restart" && cmd != "quit") {
            cout << "Game over. Enter restart to play again." << endl;
            continue;
        }

        if (cmd == "left") {
            game.move(Direction::Left, 1, cin);

        } else if (cmd == "right") {
            game.move(Direction::Right, 1, cin);

        } else if (cmd == "down") {
            game.move(Direction::Down, 1, cin);

        } else if (cmd == "clockwise") {
            game.rotate(Rotation::Clockwise, 1, cin);

        } else if (cmd == "counterclockwise") {
            game.rotate(Rotation::CounterClockwise, 1, cin);

        } else if (cmd == "drop") {
            game.drop(1, cin);

        } else if (cmd == "2drop") {
            game.drop(2, cin);

        } else if (cmd == "3right") {
            game.move(Direction::Right, 3, cin);

        } else if (cmd == "levelup") {
            game.levelUp(1);

        } else if (cmd == "leveldown") {
            game.levelDown(1);

        } else if (cmd == "random") {
            game.setRandom();

        } else if (cmd == "norandom") {
            string filename;

            if (!(cin >> filename)) break;

            game.setNoRandom(filename);

        } else if (cmd == "I" || cmd == "J" || cmd == "L" || cmd == "O" || cmd == "S" || cmd == "Z" || cmd == "T") {
            game.replaceCurrentBlock(cmd[0]);

        } else if (cmd == "restart") {
            game.restart();

        } else if (cmd == "quit") {
            break;

        } else {
            cout << "Invalid command" << endl;
        }

        game.notifyObservers(); 
    }
}
