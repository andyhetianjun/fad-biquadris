export module level2;
import <memory>;
import level;
import block;

export class Level2 : public Level {
   public:
    int getNumber() const override;
    std::unique_ptr<Block> createBlock() override;
};
