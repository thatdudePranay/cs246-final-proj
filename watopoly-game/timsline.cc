export module TimsLine;

import Unownable;
import GameContext;
import Player;

export class TimsLine : public Unownable {
  public:
    TimsLine(int position);

    void action(GameContext &game, Player &player) override;
};
