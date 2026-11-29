// create the appropriate concrete level objects

module levelfactory;
import <memory>;
import <string>;
import <stdexcept>;
import level;
import level0;
import level1;
import level2;
import level3;
import level4;



std::unique_ptr<Level> makeLevel(int n, const std::string& sequenceFile) {
    switch (n) {
        case 0: return std::make_unique<Level0>(sequenceFile);
        case 1: return std::make_unique<Level1>();
        case 2: return std::make_unique<Level2>();
        case 3: return std::make_unique<Level3>();
        case 4: return std::make_unique<Level4>();
        default: throw std::out_of_range("Invalid level");
    }
}