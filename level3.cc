export module level3;
import <memory>;
import <string>;
import <vector>;
import level;
import block;

export class Level3 : public Level {
    bool randomMode = true;
    std::vector<char> sequence;
    int sequenceIndex = 0;

   public:
    int getNumber() const override;
    std::unique_ptr<Block> createBlock() override;
    void setRandom() override;
    void setNoRandom(const std::string& filename) override;
};
