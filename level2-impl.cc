module level2;
import <memory>;
import <cstdlib>;
import block;

int Level2::getNumber() const { return 2; }

std::unique_ptr<Block> Level1::createBlock() {
    const char choices[] = "IJLOTSZ";  // The relative probabilities for Level 2
    return makeBlock(choices[std::rand() % 7], 2);
}
