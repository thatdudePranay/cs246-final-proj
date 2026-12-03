export module RandomEvent;

import <string>;
import GameContext;
import Unownable;
import Player;
import GameContext;

using namespace std;

export class RandomEvent : public Unownable {
    virtual void executeEvent(GameContext &game, Player &player) = 0;
  public:
    RandomEvent(const string &name, int position);
    void action(GameContext &game, Player &player) override final; 
};
