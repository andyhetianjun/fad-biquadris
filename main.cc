// Temporary main for testing Player

import <iostream>;
import <string>;
import <cstdlib>;
import game;
import board;
import view;

using namespace std;

// testing: prints the game board for a player
void printPlayer(const PlayerView& result) {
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

// new test function: print the game at the current state
void printGame(const Game& game) {
    GameView result = game.getView();

    cout << "High score: " << result.highScore << endl;
    cout << "Active player: " << result.activePlayer + 1 << endl;

    cout << "Player 1:" << endl;
    printPlayer(result.players[0]);

    cout << "Player 2:" << endl;
    printPlayer(result.players[1]);
}

// test everything up to now: added game
int main() {
    srand(123);

    int startLevel;

    cout << "Choose starting level (0-4): ";

    if (!(cin >> startLevel) || startLevel < 0 || startLevel > 4) {
        cout << "Invalid level" << endl;
        return 1;
    }

    // Game now manages the gameplay
    Game game{startLevel, "sequence1.txt", "sequence2.txt"};

    string cmd;

    while (!game.isGameOver()) {
        // print the whole thing through Game
        printGame(game);

        if (!(cin >> cmd)) {
            break;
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
    }

    printGame(game);

    if (game.isGameOver()) {
        cout << "Game over." << endl;

        int gameWinner = game.getWinner();
        if (game.getWinner() != 0) {
            cout << "The winner is Player " << gameWinner << " with a score of " << game.getHighScore() << endl;
        } else {
            cout << "The game ends in tie." << endl;
        }
    }
}
