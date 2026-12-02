export module level1;
import <memory>;
import level;
import block;

export class Level1 : public Level {
   public:
    int getNumber() const override;
    std::unique_ptr<Block> createBlock() override;
};
