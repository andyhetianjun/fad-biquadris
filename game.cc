// Game manages both players and game flow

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
    Player players[NUMPLAYERS];  // 2 player game
    vector<Observer*> observers;  // the observers are not owned by Game. Displays must be alive when Game uses

    int activePlayer = 0;  // tracks whose turn it currently is. 0 is player1, 1 is player2
    int highScore = 0;  // tracks the highscore between all players (persists across restarts)
    bool gameOver = false;
    int winner = 0;  // 0 means no winner yet, 1 means player1 is the winner, 2 means player2 is the winner

    // ghost, our extra feature, off by default so core is unchanged
    // ghost can be toggled for each player, {} starts it as off
    bool ghostOn[NUMPLAYERS] = {};  
    bool finishDrop();
    void chooseSpecialAction(istream& in);
    void updateHighScore();

   public:
    Game(int startLevel = 0, const string& file1 = "sequence1.txt", const string& file2 = "sequence2.txt");

    void play();  // notify observers of the initial game state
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
    void attach(Observer& observer);
    void detach(Observer& observer);

    void toggleGhost(); // turns ghost preview on /off
    void notifyObservers();

    GameView getView() const;

    bool isGameOver() const;

    int getWinner() const;

    int getHighScore() const;
}; // end game class
