export module NeedlesHall;

import RandomEvent;
import Player;
import GameContext;


export class NeedlesHall : public RandomEvent {
  public:
    NeedlesHall(int position);
    void executeEvent(GameContext &game, Player &player) override;
};
