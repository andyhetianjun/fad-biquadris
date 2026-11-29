// declare level0 block generator

export module level0;
import <memory>;
import block;
import level;

export class Level0 : public Level {
    public:
    std::unique_ptr<Block> createBlock() override;
    // todo: cycle through the sequence file
}