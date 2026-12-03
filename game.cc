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
    Player players[2];  // 2 player game
    vector<Observer*> observers;  // the observers are not owned by Game. Displays must be alive when Game uses

    int activePlayer = 0;
    int highScore = 0;
    bool gameOver = false;

    void finishDrop(istream& in);
    void chooseSpecialAction(istream& in);
    void updateHighScore();

   public:
    Game(int startLevel = 0, const string& file1 = "sequence1.txt", const string& file2 = "sequence2.txt");

    void play();  // init the game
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

    void notifyObservers();

    GameView getView() const;

    bool isGameOver() const;
};
