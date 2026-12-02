// abstract level interface for block generation
// factory method model (levelfactory.cc)

export module level;
import <memory>;
import <string>;
import <vector>;
import block;

export class Level {
   protected:
    std::vector<char> readSequence(const std::string& filename) const;

   public:
    virtual ~Level() = default;
    virtual std::unique_ptr<Block> createBlock() = 0;
    virtual int getNumber() const = 0;

    virtual void setRandom();
    virtual void setNoRandom(const std::string& filename);

    virtual bool onDrop(int rowsCleared);  // if true then request a StarBlock
    virtual void onPenaltyCleared(int rowsCleared);
};
