module level4;
import <memory>;
import <string>;
import <vector>;
import <cstdlib>;
import level;
import block;

int Level4::getNumber() const { return 4; }

std::unique_ptr<Block> Level4::createBlock() {
    char type;
    if (randomMode) {
        const char choices[] = "IJLOTSSZZ";  // relative probabilities for Level 4
        type = choices[std::rand() % 9];
    } else {
        type = sequence.at(sequenceIndex);
        sequenceIndex = (sequenceIndex + 1) % sequence.size();
    }
    return makeBlock(type, 4);
}

void Level4::setRandom() {
    randomMode = true;
}

void Level4::setNoRandom(const std::string& filename) {
    sequence = readSequence(filename);
    sequenceIndex = 0;
    randomMode = false;
}

// Counts the StarBlocks
bool Level4::onDrop(int rowsCleared) {
    if (rowsCleared > 0) {
        dropsWithoutClear = 0;
        return false;
    }

    ++dropsWithoutClear;

    if (dropsWithoutClear == 5) {
        dropsWithoutClear = 0;
        return true;
    }

    return false;
}

void Level4::onPenaltyCleared(int rowsCleared) {
    if (rowsCleared > 0) {
        dropsWithoutClear = 0;
    }
}
