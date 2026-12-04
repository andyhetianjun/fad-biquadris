// textdisplay-impl.cc prints the game as text.

module textdisplay;
import <iostream>;
import <string>;
import view;

using namespace std;

// prints two strings side by side with consistent spacing.
static void printPair(const string &first, const string& second) {
    const int columnWidth = BOARDCOLS + 6;  // margin of at least 6

    cout << first;

    // pad the first column so the second column stays aligned
    for (int i = first.size(); i < columnWidth; ++i) {
        cout << ' ';
    }// end for 

    cout << second << endl;
} //end printPair

// Print high score, both players' level/score, boards, next blocks, and game over message
void TextDisplay::notify(const GameView &view) {
    const PlayerView& p1 = view.players[0];
    const PlayerView& p2 = view.players[1];

    cout << endl;  // add one blank line just to pad
    cout << "High Score: " << view.highScore << endl;

    if (!view.gameOver) {
        cout << "Active Player: " << view.activePlayer + 1 << endl;
    } // end if

    cout << endl;

    // Display player information side by side
    printPair("Player 1", "Player 2");

    printPair("Level: " + to_string(p1.level), "Level: " + to_string(p2.level));

    printPair("Score: " + to_string(p1.score), "Score: " + to_string(p2.score));

    string border(BOARDCOLS, '-');
    printPair(border, border);

    // draw both boards from the top to bottom row
    for (int y = BOARDROWS - 1; y >= 0; --y){
        string row1;
        string row2;

        for (int x = 0; x < BOARDCOLS; ++x) {
            row1 += p1.board.cells[y][x];
            row2 += p2.board.cells[y][x];
        } // end inner for

        printPair(row1, row2);
    } // end outer for 

    printPair(border, border);

    // prepare for the next-block previews
    
    // These constants describe the size of the preview grid.
    // Width=4 because the max width of a block is 4. Height=2 because the max height of a block is 2.
    const int previewWidth = 4;
    const int previewHeight = 2;

    string previews[NUMPLAYERS][previewHeight];  // 2 previews, each preview is 2x4.

    for (int p = 0; p < NUMPLAYERS; ++p) {
        // initialize each preview with empty spaces
        for (int y = 0; y < previewHeight; ++y) {
            previews[p][y] = string(previewWidth, ' '); // 2 rows of 4 spaces
        } // end  inner for 

        // draw the next block into its preview
        for (const auto& cell : view.players[p].nextCells) {
            // replace the empty space with the block's char
            previews[p][cell.y][cell.x] = view.players[p].nextType;
        } // end inner for 
    }// end  outer for

    printPair("Next:", "Next:");

    for (int y = previewHeight - 1; y >= 0; --y) {
        printPair(previews[0][y], previews[1][y]);
    } // end for 

    // Display the final result when the game ends
    if (view.gameOver) {
        cout << endl;
        cout << "Game over!" << endl;

        if (view.winner != 0) {
            cout << "Player " << view.winner << " wins with a score of " << view.players[view.winner - 1].score << "!" << endl;
        }

        cout << "Enter restart to play again or Ctrl+D to exit." << endl;
    } // end if 

    cout << endl;
} // end notify
