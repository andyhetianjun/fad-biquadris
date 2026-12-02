// for command-line options, inits the game, starts the input loop

import <iostream>;
import <memory>;
import <vector>;
import <string>;
import <cstdlib>;
import <utility>;
import block;
import view;
import board;
import basicboard;
import level;
import levelfactory;

using namespace std;

void printBlock(const Block& b) {
    char grid[4][4];

    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            grid[y][x] = '.';
        }
    }

    for (const Position& cell : b.getCells()) {
        grid[cell.y][cell.x] = b.getType();
    }

    for (int y = 3; y >= 0; --y) {
        for (int x = 0; x < 4; ++x) {
            cout << grid[y][x];
        }
        cout << endl;
    }
}

void printBoard(const BasicBoard& board) {
    BoardView result = board.draw();

    cout << "-----------" << endl;

    for (int y = BoardHeight - 1; y >= 0; --y) {
        for (int x = 0; x < BoardWidth; ++x) {
            cout << result.cells[y][x];
        }
        cout << endl;
    }

    cout << "-----------" << endl;
}

// manual scoring test before player is implemented
int calculateScore(const DropResult& result, int level) {
    int points = 0;

    if (result.rowsCleared > 0) {
        int value = level + result.rowsCleared;
        points += value * value;
    }

    for (int generatedLevel : result.clearedBlockLevels) {
        int value = generatedLevel + 1;
        points += value * value;
    }

    return points;
}


int main() {
    srand(123);

    int startLevel;

    // testing the levels in single player
    cout << "Choose starting level (0-4): ";

    if (!(cin >> startLevel) ||
        startLevel < 0 || startLevel > 4) {
        cout << "Invalid level" << endl;
        return 1;
    }

    BasicBoard board;
    auto level = makeLevel(startLevel, "sequence1.txt");

    int score = 0;

    // test block generation
    if (!board.spawnBlock(level->createBlock())) {
        cout << "Game over" << endl;
        return 0;
    }

    auto nextBlock = level->createBlock();

    string cmd;
    while (true) {
        cout << "Level: " << level->getNumber() << endl;
        cout << "Score: " << score << endl;

        printBoard(board);

        cout << "Next:" << endl;
        printBlock(*nextBlock);

        if (!(cin >> cmd)) {
            break;
        }

        if (cmd == "left") {
            board.move(Direction::Left, 1);

        } else if (cmd == "right") {
            board.move(Direction::Right, 1);

        } else if (cmd == "down") {
            board.move(Direction::Down, 1);

        } else if (cmd == "clockwise") {
            board.rotate(Rotation::Clockwise, 1);

        } else if (cmd == "counterclockwise") {
            board.rotate(Rotation::CounterClockwise, 1);

        } else if (cmd == "drop") {
            DropResult result = board.drop();

            score += calculateScore(result, level->getNumber());

            cout << "Rows cleared: " << result.rowsCleared << endl;

            cout << "Blocks cleared: " << result.clearedBlockLevels.size() << endl;

            // Test level 4 StarBlock penalty.
            if (level->onDrop(result.rowsCleared)) {
                cout << "StarBlock penalty!" << endl;

                DropResult penalty = board.dropStar(makeBlock('*', 4));

                if (!penalty.placed) {
                    cout << "Game over: StarBlock blocked"
                         << endl;
                    break;
                }

                score += calculateScore(penalty, level->getNumber());

                level->onPenaltyCleared(penalty.rowsCleared);
            }

            // Test the next block.
            if (!board.spawnBlock(std::move(nextBlock))) {
                cout << "Game over" << endl;
                break;
            }

            nextBlock = level->createBlock();


            // testing the diff levels
        } else if (cmd == "levelup") {
            if (level->getNumber() < 4) {
                level = makeLevel(level->getNumber() + 1, "sequence1.txt");
            }

        } else if (cmd == "leveldown") {
            if (level->getNumber() > 0) {
                level = makeLevel(level->getNumber() - 1, "sequence1.txt");
            }

        } else if (cmd == "random") {
            level->setRandom();

        } else if (cmd == "norandom") {
            string filename;

            if (!(cin >> filename)) {
                break;
            }

            level->setNoRandom(filename);

        } else if (cmd == "I" || cmd == "J" || cmd == "L" || cmd == "O" || cmd == "S" || cmd == "Z" || cmd == "T") {
            if (!board.replaceCurrentBlock(makeBlock(cmd[0], level->getNumber()))) {
                cout << "Game over" << endl;
                break;
            }

        } else if (cmd == "quit") {
            break;

        } else {
            cout << "Invalid command" << endl;
        }
    }

    printBoard(board);
    cout << "Final score: " << score << endl;
}
