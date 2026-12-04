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

    // dont wanna use del-youknow what to get the bonus so we have the unwanted big 5 in private here
    // See cppreference, "The rule of three/five/zero", Rule of three: https://en.cppreference.com/cpp/language/rule_of_three
    // "Classes that manage non-copyable resources through copyable handles may have 
    //      to declare copy assignment and copy constructor private and not provide their definitions"
    Board(const Board &other);
    Board &operator=(const Board &other);



  public:
    struct Movement {
        int destination;
        int osapBonus;
    };

    Board();
    ~Board();

    //gets the square/returns square address to info based on player posn
    Square &getSquare(int position);
    const Square &getSquare(int position) const;
    Ownable *getOwnable(int position);
    Ownable *findProperty(const string &name);
    vector<const Ownable *> getOwnedProperties(const Player &owner) const;
    int countResidencesOwned(const Player &owner) const;
    int countGymsOwned(const Player &owner) const;
    Movement calculateMovement(int position, int steps) const;

    int getSize() const;
};
