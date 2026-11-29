// manages the physical board state

export module basicboard;
import board;

export class BasicBoard : public Board {
    // make a class called LandedBlock
    
    // todo: choose grid, block storage, current/next ownership, scoring interface.
    public:
    int clearRows();
    // todo: movement, rotation, collision, placement, drawing
}
