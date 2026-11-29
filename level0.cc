// declare level0 block generator

export module level0;
import <memory>;
import <string>;
import <vector>;
import block;
import level;

export class Level0 : public Level {
    std::string sequenceFile;
    std::vector<char> sequence;
    int sequenceIndex = 0;

   public:
    explicit Level0(const std::string& filename);
    int getNumber() const override;

    std::unique_ptr<Block> createBlock() override;
    // todo: cycle through the sequence file
}