export module Board;

import <vector>;
import <memory>;
import Square;
import AcademicBuilding;
import Residence;
import Gym;
import CollectOsap;
import PayTuition;
import GooseNesting;
import CoopFee;

using namespace std;

export class Board{
    vector<unique_ptr<Square>> squares;

  public:
    Board();

    //gets the square/returns square address to info based on player posn
    Square &getSquare(int position);
    const Square &getSquare(int position) const;

    int getSize() const;

    Board(const Board &other) = delete;
    Board &operator=(const Board &other) = delete;

    ~Board() = default;
};
