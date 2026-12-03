export module Board;

import <vector>;
import <memory>;
import Square;
import Ownable;
import Player;
import <string>;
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
    struct Movement {
        int destination;
        Money osapBonus;
    };

    Board();

    //gets the square/returns square address to info based on player posn
    Square &getSquare(int position);
    const Square &getSquare(int position) const;
    Ownable *getOwnable(int position);
    Ownable *findProperty(const string &name);
    vector<const Ownable *> getOwnedProperties(const Player &owner) const;
    int countResidencesOwned(const Player &owner) const;
    int countGymsOwned(const Player &owner) const;
    Movement calculateMovement(int position, long long steps) const;

    int getSize() const;

    Board(const Board &other) = delete;
    Board &operator=(const Board &other) = delete;

    ~Board();
};
