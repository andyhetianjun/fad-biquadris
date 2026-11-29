// abstract level interface for block generation
// factory method model (levelfactory.cc)

export module level;
import <memory>;
import block;

export class Level{
    public:
    virtual ~Level() = default;
    virtual std::unique_ptr<Block> createBlock() = 0;
}
