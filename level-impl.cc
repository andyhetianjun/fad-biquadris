// implement shared Level behavior

module level;
import <string>;

void Level::setRandom() {

}

void Level::setNoRandom(const std::string& filename) {

}

bool Level::onDrop(int rowsCleared) {
    return false;
}

void Level::onPenaltyCleared(int rowsCleared) {

}