export module SLC;

import RandomEvent;
import Player;
import GameContext;

export class SLC : public RandomEvent {
  public:
    SLC(int position);
    void executeEvent(GameContext &game, Player &player) override;
};
