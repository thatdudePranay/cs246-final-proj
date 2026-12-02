export module GoToTims;

import Unownable;
import GameContext;
import Player;

export class GoToTims : public Unownable {
  public:
    GoToTims(int position);
    void action(GameContext &game, Player &player) override;
};
