// implement turns, restart, special actions, observer notifs

module game;
import <string>;
import <iostream>;
import board;
import view;
import player;
import observer;

using namespace std;

Game::Game(int startLevel, const string& file1, const string& file2)
    : players{Player{startLevel, file1}, Player{startLevel, file2}} {}

bool Game::isGameOver() const {
    return gameOver;
}

void Game::play() {
    notifyObservers();
}

void Game::restart() {
    players[0].restart();
    players[1].restart();

    activePlayer = 0;
    gameOver = false;
    winner = 0;
}

void Game::switchTurn() {
    activePlayer = 1 - activePlayer;  // alternates between 0 and 1 (player 1 and player 2)
}

void Game::move(Direction dir, int multiplier, istream& in) {
    if (gameOver || multiplier <= 0) return;

    MoveResult result = players[activePlayer].move(dir, multiplier);

    // Heavy effect may cause an automatic drop
    if (result.needsDrop) {
        drop(1, in);
    }
}

void Game::rotate(Rotation dir, int multiplier, istream& in) {
    if (gameOver || multiplier <= 0) return;

    MoveResult result = players[activePlayer].rotate(dir, multiplier);

    // Heavy effect may cause an automatic drop
    if (result.needsDrop) {
        drop(1, in);
    }
}

void Game::drop(int multiplier, istream& in) {
    if (gameOver || multiplier <= 0) return;

    int pendingActions = 0;

    // Drop all blocks for the same player. (accounts for the 3drop scenario)
    for (int i = 0; i < multiplier && !gameOver; ++i) {
        if (finishDrop()) {
            ++pendingActions;
        }
    }

    // Stop if the player lost during any of the drops.
    if (gameOver) return;

    // Resolve special actions after all drops are completed.
    for (int i = 0; i < pendingActions && !gameOver; ++i) {
        chooseSpecialAction(in);

        if (!in) break;
    }

    // End the turn only after the complete command.
    if (!gameOver) {
        switchTurn();
    }
}

bool Game::finishDrop() {
    TurnResult result = players[activePlayer].drop();  // execute the drop command in Player

    updateHighScore();  // preserve the high score

    if (result.gameOver) {
        gameOver = true;
        winner = 2 - activePlayer;
        return false;  // if the game isn't over, continue
    }

    // Report whether this placement earned a special action.
    return result.ordinary.rowsCleared >= 2;
}

void Game::chooseSpecialAction(istream& in) {
    Player& opponent = players[1 - activePlayer];

    string action;

    while (true) {
        cout << "Choose a special action (blind, heavy, force): " << endl;

        if (!(in >> action)) return;

        if (action == "blind") {
            opponent.applyBlind();
            return;
        } else if (action == "heavy") {
            opponent.applyHeavy();
            return;
        } else if (action == "force") {
            string type;

            while (true) {
                cout << "Choose a block to force: " << endl;

                if (!(in >> type)) return;

                // check if the input is a valid block
                if (type.size() == 1 && string{"IJLOSTZ"}.find(type[0]) != string::npos) {
                    if (!opponent.replaceCurrentBlock(type[0])) {
                        gameOver = true;
                        winner = activePlayer + 1;
                    }

                    return;
                } else {
                    cout << "Invalid block" << endl;
                }
            }
        }  // to add more special actions, just add an else if branch

        cout << "Invalid special action" << endl;  // player enter a special action again
    }
}

void Game::levelUp(int multiplier) {
    if (!gameOver) {
        for (int i = 0; i < multiplier; ++i) {
            players[activePlayer].levelUp();
        }
    }
}

void Game::levelDown(int multiplier) {
    if (!gameOver) {
        for (int i = 0; i < multiplier; ++i) {
            players[activePlayer].levelDown();
        }
    }
}

void Game::setRandom() {
    if (!gameOver) {
        players[activePlayer].setRandom();
    }
}

void Game::setNoRandom(const string& filename) {
    if (!gameOver) {
        players[activePlayer].setNoRandom(filename);
    }
}

void Game::replaceCurrentBlock(char type) {
    //  If the replaced block cannot fit into the board, then the player automatically loses
    if (!gameOver && !players[activePlayer].replaceCurrentBlock(type)) {
        gameOver = true;
        winner = 2 - activePlayer;
    }
}

void Game::attach(Observer& observer) {
    for (Observer* existing : observers) {
        if (existing == &observer) {  // prevent the same observer from being attached twice
            return;
        }
    }

    observers.push_back(&observer);  // attach the observer
}

void Game::detach(Observer& observer) {
    for (auto it = observers.begin(); it != observers.end(); ++it) {  // Iterator for vector (vector of observers)
        if (*it == &observer) {
            observers.erase(it);
            return;
        }
    }
}

// turns the ghost to the opposite of what it was for the player whose turn it is 
// on if it was off, off if it was on
void Game::toggleGhost() {
    ghostOn[activePlayer]= !ghostOn[activePlayer];
} // end toggleGhost


void Game::notifyObservers() {
    // collect the current game information needed by the displays
    GameView snapshot = getView();

    // Notify each observer using the same game view
    // Each observer decides how to display the information.
    for (Observer* observer : observers) {
        observer->notify(snapshot);
    }
}

GameView Game::getView() const {  // was originally called draw in the UML but getView is a better name
    GameView result;

    // collect both players' board, level, score, and next block
    result.players[0] = players[0].draw();
    result.players[1] = players[1].draw();

    // include info managed by Game and not Player
    result.highScore = highScore;
    result.activePlayer = activePlayer;
    result.gameOver = gameOver;
    result.winner = winner;

    // with the ghost off, the boards look exactly like the core game
    // board always marks ghost cells. so game is where we see if it is displayed or not
    // if ghost is off then we have to turn ghost cells back into ' '
    for (int p = 0; p < NUMPLAYERS; ++p) {
        if (!ghostOn[p]) {
            for (int y = 0; y < BOARDROWS; ++y) {
                for (int x = 0; x < BOARDCOLS; ++x) {
                    if (result.players[p].board.cells[y][x] == GHOSTCELL) {
                        result.players[p].board.cells[y][x] = ' ';
                    } // end inner if
                } //end x for looop
            }//end y for loop
        } //end outer if
    } // end p for looop

    return result;
}

void Game::updateHighScore() {
    int score = players[activePlayer].getScore();

    if (score > highScore) {
        highScore = score;
    }
}

int Game::getWinner() const {
    return winner;
}

int Game::getHighScore() const {
    return highScore;
}
