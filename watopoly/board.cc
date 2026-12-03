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
import Monopoly;

using namespace std;

export class Board{
    vector<unique_ptr<Monopoly>> monopolies;
    vector<unique_ptr<Square>> squares;
    void addAcademicBuilding(const string &name, int position, int purchaseCost, int improvementCost, const vector<int> &tuition, Monopoly *monopoly);

  public:
    Board();

    //gets the square/returns square address to info based on player posn
    Square &getSquare(int position);
    const Square &getSquare(int position) const;

    int getSize() const;

    Board(const Board &other) = delete;
    Board &operator=(const Board &other) = delete;

    ~Board();
};
