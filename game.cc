// Game coordinates the two players, turn switching, special actions, and game-over conditions.
// We let Player handle scoring and block generation, and Board handle physical board mechanics.
// This separation promotes high cohesion and low coupling.

export module game;

import <vector>;
import <string>;
import <iostream>;
import player;
import observer;
import board;
import view;

using namespace std;

export class Game {
    Player players[NUMPLAYERS];   // 2 player game
    vector<Observer*> observers;  // the observers are not owned by Game. Displays must be alive when Game uses

    int activePlayer = 0;  // tracks whose turn it currently is. 0 is player1, 1 is player2
    int highScore = 0;     // tracks the highscore between all players (persists across restarts)
    bool gameOver = false;
    int winner = 0;  // 0 means no winner yet, 1 means player1 is the winner, 2 means player2 is the winner

    // ghost, our extra feature, off by default so core is unchanged
    // ghost can be toggled for each player, {} starts it as off
    bool ghostOn[NUMPLAYERS] = {};

    // Handles a single drop and returns true if a special action was earned.
    bool finishDrop();

    // Prompts the active player to choose a special action against the opponent.
    void chooseSpecialAction(istream& in);

    // Updates the shared high score if the active player's score exceeds it.
    void updateHighScore();

   public:
    Game(int startLevel = 0, const string& file1 = "sequence1.txt", const string& file2 = "sequence2.txt");

    // Notify observers of the initial game state
    void play();

    // Restart both players. Maintain the high score.
    void restart();
    void switchTurn();

    void move(Direction dir, int multiplier, istream& in);
    void rotate(Rotation dir, int multiplier, istream& in);
    void drop(int multiplier, istream& in);

    void levelUp(int multiplier);
    void levelDown(int multiplier);

    void setRandom();
    void setNoRandom(const string& filename);

    void replaceCurrentBlock(char type);

    // Registers and unregisters non-owning references to observers.
    void attach(Observer& observer);
    void detach(Observer& observer);

    void toggleGhost();  // turns ghost preview on /off

    // Notifies all registered observers of the current game state.
    void notifyObservers();

    // Returns a snapshot of both players and the overall game state.
    // This allows displays to access game information without modifying it.
    GameView getView() const;

    bool isGameOver() const;

    int getWinner() const;

    int getHighScore() const;
};
