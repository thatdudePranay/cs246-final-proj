export module PayTuition;

import Unownable;
import GameContext;
import Player;

export class Tuition : public Unownable {
  public:
    Tuition(int position);
    void action(GameContext &game, Player &player) override;
};
