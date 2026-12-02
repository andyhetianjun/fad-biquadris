module level;
import <string>;
import <fstream>;
import <vector>;
import <stdexcept>;

void Level::setRandom() {}

void Level::setNoRandom(const std::string& filename) {}

bool Level::onDrop(int rowsCleared) {
    return false;
}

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
