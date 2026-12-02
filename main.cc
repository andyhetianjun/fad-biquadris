// Temporary main for testing Player

import <iostream>;
import <string>;
import <cstdlib>;
import player;
import board;
import view;

using namespace std;


// test; replaced printBlock and printBoard
void printPlayer(const Player& player) {
    PlayerView result = player.draw();

    // draw board
    cout << "Level: " << result.level << endl;
    cout << "Score: " << result.score << endl;
    cout << "-----------" << endl;

    for (int y = BoardHeight - 1; y >= 0; --y) {
        for (int x = 0; x < BoardWidth; ++x) {
            cout << result.board.cells[y][x];
        }
        cout << endl;
    }

    cout << "-----------" << endl;

    // draw next block.
    char grid[4][4];

    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            grid[y][x] = ' ';
        }
    }

    for (const auto& cell : result.nextCells) {
        grid[cell.y][cell.x] = result.nextType;
    }

    cout << "Next:" << endl;

    for (int y = 3; y >= 0; --y) {
        for (int x = 0; x < 4; ++x) {
            cout << grid[y][x];
        }
        cout << endl;
    }
}

// test everything up to now: added player
int main() {
    srand(123);

    int startLevel;

    cout << "Choose starting level (0-4): ";

    if (!(cin >> startLevel) || startLevel < 0 || startLevel > 4) { 
        cout << "Invalid level" << endl;
        return 1;
    }

    Player player{startLevel, "sequence1.txt"};

    string cmd;
    bool gameOver = false;

    while (!gameOver) {
        printPlayer(player);  // prints everything

        if (!(cin >> cmd)) {
            break;
        }

        MoveResult movement;
        bool shouldDrop = false;

        // commands
        if (cmd == "left") {
            movement = player.move(Direction::Left, 1);

        } else if (cmd == "right") {
            movement = player.move(Direction::Right, 1);

        } else if (cmd == "down") {
            movement = player.move(Direction::Down, 1);

        } else if (cmd == "clockwise") {
            movement = player.rotate(Rotation::Clockwise, 1);

        } else if (cmd == "counterclockwise") {
            movement = player.rotate(
                Rotation::CounterClockwise, 1);

        } else if (cmd == "drop") {
            shouldDrop = true;

        } else if (cmd == "levelup") {
            player.levelUp();

        } else if (cmd == "leveldown") {
            player.levelDown();

        } else if (cmd == "random") {
            player.setRandom();

        } else if (cmd == "norandom") {
            string filename;

            if (!(cin >> filename)) {
                break;
            }

            player.setNoRandom(filename);

        } else if (cmd == "I" || cmd == "J" || cmd == "L" || cmd == "O" || cmd == "S" || cmd == "Z" || cmd == "T") {
            if (!player.replaceCurrentBlock(cmd[0])) {
                gameOver = true;
            }

        // test the special effects
        } else if (cmd == "blind") {
            player.applyBlind();

        } else if (cmd == "heavy") {
            player.applyHeavy();

        } else if (cmd == "restart") {
            player.restart();

        } else if (cmd == "quit") {
            break;

        } else {
            cout << "Invalid command" << endl;
        }

        // Heavy can request an automatic drop.
        if (!gameOver && (shouldDrop || movement.needsDrop)) {
            TurnResult result = player.drop();

            cout << "Rows cleared: " << result.ordinary.rowsCleared << endl;

            cout << "Blocks cleared: " << result.ordinary.clearedBlockLevels.size() << endl;

            if (result.penalty.placed) {
                cout << "StarBlock penalty!" << endl;
            }

            gameOver = result.gameOver;
        }
    }

    printPlayer(player);  // prints everything

    if (gameOver) {
        cout << "Game over" << endl;
    }

    cout << "Final score: " << player.getScore() << endl;
}
