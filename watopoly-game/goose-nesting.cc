export module GooseNesting;

import Unownable;
import GameContext;
import Player;

export class GooseNesting : public Unownable {
  public:
    GooseNesting(int position);
    // return a string to say they are getting attacked
    // or just handle in game?? based on posn
    void action(GameContext &game, Player &player) override;
};
