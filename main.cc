// for command-line options, inits the game, starts the input loop

import <iostream>;
import <memory>;
import <vector>;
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

int main() {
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

    BasicBoard board;

    if (!board.spawnBlock(makeBlock('J', 0))) {
        cout << "Spawn failed" << endl;
        return 1;
    }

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