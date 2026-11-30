// implement shared Level behavior

module level;
import <string>;

void Level::setRandom() {

}

void Level::setNoRandom(const std::string&) {

}

bool Level::onDrop(int) {
    return false;
}

void Level::onPenaltyCleared(int) {
    
}