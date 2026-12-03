module textdisplay;
import <iostream>;
import <string>;
import view;

using namespace std;

// Prints two strings side by side with consistent spacing.
static void printPair(const string& first, const string& second) {
    const int columnWidth = BoardWidth + 6;

    cout << first;

    // pad the first column so the second column stays aligned
    for (int i = first.size(); i < columnWidth; ++i) {
        cout << ' ';
    }

    cout << second << endl;
}

void TextDisplay::notify(const GameView& view) {
    const PlayerView& p1 = view.players[0];
    const PlayerView& p2 = view.players[1];

    cout << "High Score: " << view.highScore << endl;

    if (!view.gameOver) {
        cout << "Active Player: " << view.activePlayer + 1 << endl;
    }

    cout << endl;

    // Display player information side by side
    printPair("Player 1", "Player 2");

    printPair("Level: " + to_string(p1.level), "Level: " + to_string(p2.level));

    printPair("Score: " + to_string(p1.level), "Score: " + to_string(p2.level));


}
