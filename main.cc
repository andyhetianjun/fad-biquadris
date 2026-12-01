// for command-line options, inits the game, starts the input loop

import <iostream>;
import <memory>;
import <vector>;
import <string>;
import block;
import view;
import board;
import basicboard;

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

int main() {
    // testing block rotate
    auto b = makeBlock('J', 0);

    cout << "Original:" << endl;
    printBlock(*b);

    cout << "Clockwise:" << endl;
    b->rotateCW();
    printBlock(*b);

    cout << "Counterclockwise:" << endl;
    b->rotateCCW();
    printBlock(*b);

    cout << "Counterclockwise:" << endl;
    b->rotateCCW();
    printBlock(*b);

    cout << "Counterclockwise:" << endl;
    b->rotateCCW();
    printBlock(*b);


    // test basic board
    BasicBoard board;

    // Hard coded sequence
    char sequence[] = {'I', 'J', 'L', 'O', 'S', 'Z', 'T'};
    int index = 0;


    board.spawnBlock(makeBlock(sequence[index], 0));

    printBoard(board);

    string cmd;

    while (cin >> cmd) {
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

            cout << "Rows cleared: "
                 << result.rowsCleared << endl;

            cout << "Blocks cleared: "
                 << result.clearedBlockLevels.size() << endl;

            index = (index + 1) % 7;

            if (!board.spawnBlock(makeBlock(sequence[index], 0))) {
                cout << "Game over" << endl;
                break;
            }
        } else if (cmd == "I" || cmd == "J" ||
                   cmd == "L" || cmd == "O" ||
                   cmd == "S" || cmd == "Z" ||
                   cmd == "T") {
            if (!board.replaceCurrentBlock(
                    makeBlock(cmd[0], 0))) {
                cout << "Game over" << endl;
                break;
            }
        }

        printBoard(board);
    }
}