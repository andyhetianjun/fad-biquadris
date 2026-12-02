module level1;
import <memory>;
import <cstdlib>;
import block;

int Level1::getNumber() const { return 1; }

std::unique_ptr<Block> Level1::createBlock() {
    const char choices[] = "IIJJLLOOTTSZ";  // The relative probabilities for Level 1
    return makeBlock(choices[std::rand() % 12], 1);
}
