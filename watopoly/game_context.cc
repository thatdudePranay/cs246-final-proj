export module GameContext;

import Player;

export class GameContext {
  public:
    virtual void movePlayer(Player &player, int steps) = 0;
    virtual void sendToTims(Player &player) = 0;
    virtual void awardMoney(Player &player, int amount) = 0;
    virtual void requestPayment(Player &player, int amount) = 0;

    //define what other square specfic possible moves here later on

    virtual ~GameContext() = default;
};
