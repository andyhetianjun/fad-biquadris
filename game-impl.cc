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
    // Reset both players' boards, levels, scores, and blocks.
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

    // Heavy special effect may cause an automatic drop.
    // Reuse drop() so automatic and manual drops can follow the same logic for
    //  scoring, special effects, and turn switching.
    if (result.needsDrop) {
        drop(1, in);
    }
}

void Game::rotate(Rotation dir, int multiplier, istream& in) {
    if (gameOver || multiplier <= 0) return;

    MoveResult result = players[activePlayer].rotate(dir, multiplier);

    // Handle automatic drops using same logic as move()
    if (result.needsDrop) {
        drop(1, in);
    }
}

void Game::drop(int multiplier, istream& in) {
    if (gameOver || multiplier <= 0) return;

    // Counts the special actions earned across all drops in this command.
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

        if (!in) break;  // Stop prompting if the input stream fails or reaches EOF.
    }

    // End the turn only after the complete command.
    if (!gameOver) {
        switchTurn();
    }
}

bool Game::finishDrop() {
    // We let Player handle block placement, row clearing, scoring, the Level 4 penalty,
    //  and spawning the next block.
    TurnResult result = players[activePlayer].drop();

    updateHighScore();  // Update the high score after the drop.

    // If Player reports a placement failure, then the opponent wins.
    if (result.gameOver) {
        gameOver = true;
        winner = 2 - activePlayer;  // Convert the opponent's index to player number
        return false;               // No special action if the game is over.
    }

    // Report whether this placement earned a special action.
    // (Only rows cleared by the ordinary block count)
    return result.ordinary.rowsCleared >= 2;
}

void Game::chooseSpecialAction(istream& in) {
    // Reference to the opponent without copying the object.
    Player& opponent = players[1 - activePlayer];

    string action;

    // Keep prompting until a valid special action is chosen or input ends.
    while (true) {
        cout << "Choose a special action (blind, heavy, force): " << endl;

        if (!(in >> action)) return;

        // Blind and Heavy are applied through the Decorator Pattern.
        // Player wraps its existing board without losing its basicboard state.
        if (action == "blind") {
            opponent.applyBlind();
            return;
        } else if (action == "heavy") {
            opponent.applyHeavy();
            return;
        } else if (action == "force") {  // Unlike Blind and Heavy, Force is only a one-time replacement
            string type;

            while (true) {
                cout << "Choose a block to force: " << endl;

                if (!(in >> type)) return;

                // Check if the input is a valid block
                if (type.size() == 1 && string{"IJLOSTZ"}.find(type[0]) != string::npos) {
                    // If the forced block cannot fit at its spawn position, the opponent loses.
                    if (!opponent.replaceCurrentBlock(type[0])) {
                        gameOver = true;
                        winner = activePlayer + 1;
                    }

                    return;
                } else {
                    cout << "Invalid block" << endl;
                }
            }
        }  // To add more special actions, just add an else if branch

        cout << "Invalid special action" << endl;  // Player to enter a special action again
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
    // Find the observer by comparing its address.
    for (auto it = observers.begin(); it != observers.end(); ++it) {  // Iterator for vector of observers
        if (*it == &observer) {
            // Remove the reference without affecting the observer's lifetime.
            observers.erase(it);
            return;
        }
    }
}

// turns the ghost to the opposite of what it was for the player whose turn it is
// on if it was off, off if it was on
void Game::toggleGhost() {
    ghostOn[activePlayer] = !ghostOn[activePlayer];
}  // end toggleGhost

void Game::notifyObservers() {
    // Collect the current game state so all observers recieve the same snapshot
    GameView snapshot = getView();

    // Game interacts with displays through the abstract Observer interface.
    // This allows new display types to be added without modifying Game. (low coupling, resilience to change)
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

    // With the ghost feature off, the boards look exactly like the core game.
    // Board always marks ghost cells. so Game is where we see if it is displayed or not
    // If ghost is off then we have to turn ghost cells back into ' '.
    for (int p = 0; p < NUMPLAYERS; ++p) {
        if (!ghostOn[p]) {
            for (int y = 0; y < BOARDROWS; ++y) {
                for (int x = 0; x < BOARDCOLS; ++x) {
                    if (result.players[p].board.cells[y][x] == GHOSTCELL) {
                        result.players[p].board.cells[y][x] = ' ';
                    }  // end inner if
                }  // end x for looop
            }  // end y for loop
        }  // end outer if
    }  // end p for looop

    return result;
}

void Game::updateHighScore() {
    int score = players[activePlayer].getScore();

    // highScore is shared between both players and can only increase.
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
