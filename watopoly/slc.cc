export module SLC;

import RandomEvent;
import Player;
import GameContext;

export class SLC : public RandomEvent {
  public:
    SLC(int position);
    void action(GameContext &game, Player &player);
};
