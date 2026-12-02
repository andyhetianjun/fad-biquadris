export module level4;
import <memory>;
import <string>;
import <vector>;
import level;
import block;

export class Level4 : public Level {
    bool randomMode = true;
    std::vector<char> sequence;
    int sequenceIndex = 0;
    int dropsWithoutClear = 0;

   public:
    int getNumber() const override;
    std::unique_ptr<Block> createBlock() override;
    void setRandom() override;
    void setNoRandom(const std::string& filename) override;
    bool onDrop(int rowsCleared) override;
    void onPenaltyCleared(int rowsCleared) override;
};
