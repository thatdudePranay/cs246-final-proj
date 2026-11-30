export module CoopFee;

import Unownable;
import GameContext;
import Player;

export class CoopFee : public Unownable {
  public:
    CoopFee(int position);

    void action(GameContext &game, Player &player) override;
};
