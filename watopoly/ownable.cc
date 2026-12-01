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
    Player *getOwner() const override;
    void setOwner(Player *owner) override;
    int getPurchaseCost() const;
    bool isMortgaged() const override;
    // to change what the current bool is at, to -> status
    void setMortgaged(bool status) override;

    void action(GameContext &game, Player &player) override;

    ~Ownable() override = default;
    
    bool isOwnable() const override;
};
