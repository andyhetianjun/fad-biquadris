module level3;
import <memory>;
import <string>;
import <vector>;
import <cstdlib>;
import level;
import block;

int Level3::getNumber() const { return 3; }

std::unique_ptr<Block> Level3::createBlock() {
    char type;
    if (randomMode) {
        const char choices[] = "IJLOTSSZZ";  // The relative probabilities for Level 3
        type = choices[std::rand() % 9];
    } else {
        type = sequence.at(sequenceIndex);
        sequenceIndex = (sequenceIndex + 1) % sequence.size();
    }
    return makeBlock(type, 3);
}

void Level3::setRandom() {
    randomMode = true;
}

void Level3::setNoRandom(const std::string& filename) {
    sequence = readSequence(filename);
    sequenceIndex = 0;
    randomMode = false;
}
