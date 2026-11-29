export module Ownable;

import <string>;
import Square;
import Player;
import GameContext;

using namespace std;

export class Ownable : public Square {
    Player *owner;
    int purchaseCost;
    bool mortgaged;

  protected:
    virtual int calculateFee(GameContext &game) const = 0;

  public:
    Ownable(const string &name, int position, int purchaseCost);
    Player *getOwner() const;
    void setOwner(Player *owner);
    int getPurchaseCost() const;
    bool isMortgaged() const;
    // to change what the current bool is at, to -> status
    void setMortgaged(bool status);

    void action(GameContext &game, Player &player) override;

    ~Ownable() override = default;
};
