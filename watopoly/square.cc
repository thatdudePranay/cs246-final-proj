export module Square;

import <string>;
import GameContext;
import Player;

using namespace std;

export class Square {
    string name;
    int position;

  public: 
    Square(const string &name, int position);
    string getName() const;
    int getPosition() const;
    virtual void action(GameContext &game, Player &player) = 0;
    virtual ~Square() = default;

    // methods for saving properties 
    // adding these methods because saveManager looks at a square
    // squares that are ownable will thus be able to use the overridden methods
    // without them, they won't have access to Ownable class's methods
    // * can't be pure virtual or every subclass will need implementation

    virtual bool isOwnable() const;
    virtual Player *getOwner() const;
    virtual void setOwner(Player *owner);
    virtual bool isMortgaged() const;
    virtual void setMortgaged(bool status);
    virtual int getImprovements() const;
    virtual void buildImprovement();
};
