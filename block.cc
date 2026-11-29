// declare Block and the 7 subblocks and the Starblock

export module block;

export class Block {
    public:
    virtual ~Block() = default;
    void rotateCW();
    void rotateCCW();

    char getType() const;
    int getGeneratedLevel() const;
    bool isHeavy() const;

    const std::vector<Position> &getCells() const;
}

export class IBlock : public Block{
    // todo: initialize I block
};

export class JBlock : public Block{
    // todo: initialize J block
};

export class LBlock : public Block{
    // todo: initialize L block
};

export class OBlock : public Block{
    // todo: initialize O block
};

export class SBlock : public Block{
    // todo: initialize S block
};

export class ZBlock : public Block{
    // todo: initialize Z block
};

export class TBlock : public Block{
    // todo: initialize T block
};

export class StarBlock : public Block{
    // todo: initialize Star block
};
