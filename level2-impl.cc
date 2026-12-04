module level2;
import <memory>;
import <cstdlib>;
import block;
import <string>;

using namespace std;

int Level2::getNumber() const { 
    return 2; 
} //end getNumber

unique_ptr<Block> Level2::createBlock() {
    // probabilities for Level 2 are all equal
    const string choices = "IJLOTSZ";  

    // picks random letter from choices
    return makeBlock(choices[rand() % choices.length()], getNumber());
} //end createBlock
