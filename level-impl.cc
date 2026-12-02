module level;
import <string>;
import <fstream>;
import <vector>;
import <stdexcept>;

// empty implementation because only level 3 and 4 needs this (their impl overrides this)
void Level::setRandom() {}

// empty implementation because only level 3 and 4 needs this (their impl overrides this)
void Level::setNoRandom(const std::string& filename) {} 

bool Level::onDrop(int rowsCleared) {  // level4-impl overrides this
    return false;
}

// empty implementation because only level 4 needs this (its impl overrides this)
void Level::onPenaltyCleared(int rowsCleared) {}

std::vector<char> Level::readSequence(const std::string& filename) const {
    std::vector<char> sequence;

    std::ifstream file{filename};

    if (!file) {
        throw std::runtime_error("Cannot open sequence file: " + filename);
    }

    char type;
    while (file >> type) {
        if (type != 'I' && type != 'S' && type != 'Z' && type != 'J' && type != 'L' && type != 'T' && type != 'O') {
            throw std::runtime_error("Invalid block in sequence: " + filename);
        }
        sequence.emplace_back(type);
    }

    if (sequence.empty()) {
        throw std::runtime_error("Empty sequence file: " + filename);
    }

    return sequence;
}
