module level3;
import <memory>;
import <string>;
import <vector>;
import <cstdlib>;
import level;
import block;

using namespace std;

int Level3::getNumber() const { 
    return 3; 
} //ends getNumber

unique_ptr<Block> Level3::createBlock() {
    char type;

    if (randomMode) {
        // relative probabilities for Level 3 with S and Z being twice as likely 
        const string choices = "IJLOTSSZZ";  

        // type is picked randomly out of choices
        type = choices[rand() % choices.length()];
    } //ends if statement
    else {
        type = sequence.at(sequenceIndex);
        sequenceIndex = (sequenceIndex + 1) % sequence.size();
    } // ends else statement
    return makeBlock(type, getNumber());
} // ends createBlock 

void Level3::setRandom() {
    randomMode = true;
} // ends setRandom

// reads from file instead
void Level3::setNoRandom(const string &filename) {
    sequence = readSequence(filename);
    sequenceIndex = 0;
    randomMode = false;
}//ends setNoRandom
