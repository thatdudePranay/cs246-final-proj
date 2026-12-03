export module GameContext;

import Player;
import <string>;

export class GameContext {
  public:
    virtual void movePlayer(Player &player, long long steps) = 0;
    virtual void sendToTims(Player &player) = 0;
    virtual void awardMoney(Player &player, Money amount) = 0;
    virtual void requestPayment(Player &player, Money amount, Player *creditor = nullptr) = 0;
    virtual void offerPurchase(int position) = 0; // added to make purchase offers
    virtual void offerTuitionChoice(Player &player) = 0;

    //define what other square specfic possible moves here later on
    virtual int countResidencesOwned(const Player &player) const = 0;
    virtual int countGymsOwned(const Player &player) const = 0;
    virtual int rollDie() = 0;
    virtual int randomInt(int low, int high) = 0;
    virtual bool tryAwardCup(Player &player) = 0;
    virtual void addMessage(const std::string &message) = 0;
    virtual ~GameContext() = default;
};
