// block generation from sequence files

module level0;
import <memory>;
import <string>;
import <fstream>;
import <stdexcept>;
import block;

int Level0::getNumber() const { return 0; }

Level0::Level0(const std::string& filename) : sequenceFile{filename} {
    std::ifstream file{sequenceFile};

    if (!file) {
        throw std::runtime_error("Cannot open sequence file");
    }

    char blockIn;
    while (file >> blockIn) {
        if (blockIn != 'I' && blockIn != 'S' && blockIn != 'Z' && blockIn != 'J' && blockIn != 'L' && blockIn != 'T' && blockIn != 'O'){
            throw std::runtime_error("Invalid sequence");
        }
        sequence.emplace_back(blockIn);
    }

    if (sequence.empty()) {
        throw std::runtime_error("Empty sequence file");
    }
}

std::unique_ptr<Block> Level0::createBlock() {
    char type = sequence.at(sequenceIndex);

    sequenceIndex = (sequenceIndex + 1) % sequence.size();

    return makeBlock(type, 0);
}
