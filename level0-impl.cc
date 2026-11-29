// block generation from sequence files

module level0;
import <memory>;
import <string>;
import block;

int Level0::getNumber() const { return 0; }

Level0::Level0(const std::string& filename) : sequenceFile{filename} {}

std::unique_ptr<Block> Level0::createBlock() {
    // todo
}