module level4;
import <memory>;
import <string>;
import <vector>;
import <cstdlib>;
import level;
import block;

using namespace std;

// star block drops after this many drops in a row without clearing a row
const int DROPSPERSTAR = 5;

int Level4::getNumber() const { 
    return 4; 
} // ends getNumber

unique_ptr<Block> Level4::createBlock() {
    char type;
    if (randomMode) {

        // relative probabilities for Level 4 with S and Z being twice as likely
        const string choices = "IJLOTSSZZ";  
        type = choices[rand() % choices.length()];
    } // ends if statement 
    else {
        type = sequence.at(sequenceIndex);
        sequenceIndex = (sequenceIndex + 1) % sequence.size();
    } // ends else statement 
    return makeBlock(type, getNumber());
}// ends createBlock

void Level4::setRandom() {
    randomMode = true;
}//ends setRandom

void Level4::setNoRandom(const string &filename) {
    sequence = readSequence(filename);
    sequenceIndex = 0;
    randomMode = false;
} // ends setNoRandom

// Counts the StarBlocks
bool Level4::onDrop(int rowsCleared) {
    if (rowsCleared > 0) {
        dropsWithoutClear = 0;
        return false;
    } //ends if statement 

    ++dropsWithoutClear;

    if (dropsWithoutClear == DROPSPERSTAR) {
        dropsWithoutClear = 0;
        return true;
    } //ends if statement

    return false;
} // ends onDrop

void Level4::onPenaltyCleared(int rowsCleared) {
    if (rowsCleared > 0) {
        dropsWithoutClear = 0;
    } //ends if statement
} // ends onPenaltyCleared
