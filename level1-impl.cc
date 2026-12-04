module level1;
import <memory>;
import <string>;
import <cstdlib>;
import block;

using namespace std;

int Level1::getNumber() const { 
    return 1; 
} //end getNumber

unique_ptr<Block> Level1::createBlock() {
     // relative probabilities for Level 1 with letter listed twice being twice as likely 
    const string choices = "IIJJLLOOTTSZ"; 

    // picks random letter from choices 
    return makeBlock(choices[rand() % choices.length()], getNumber());
} // end createBlock
