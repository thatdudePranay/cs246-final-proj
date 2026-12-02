export module Board;

import <vector>;
import <memory>;
import Square;
import Ownable;
import Player;
import <string>;

using namespace std;

export class Board{
    vector<unique_ptr<Square>> squares;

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

    ~Board() = default;
};
