export module NeedlesHall;

import RandomEvent;
import Player;
import GameContext;


export class NeedlesHall : public RandomEvent {
    void executeEvent(GameContext &game, Player &player) override;
  public:
    NeedlesHall(int position);
    void executeEvent(GameContext &game, Player &player) override;
};
