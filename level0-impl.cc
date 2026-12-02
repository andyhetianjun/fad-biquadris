// block generation from sequence files

module level0;
import <memory>;
import <string>;
import <fstream>;
import <stdexcept>;
import block;

int Level0::getNumber() const { return 0; }

Level0::Level0(const std::string& filename) : sequenceFile{filename}, sequence{readSequence(sequenceFile)} {}

std::unique_ptr<Block> Level0::createBlock() {
    char type = sequence.at(sequenceIndex);

    sequenceIndex = (sequenceIndex + 1) % sequence.size();

    return makeBlock(type, 0);
}
