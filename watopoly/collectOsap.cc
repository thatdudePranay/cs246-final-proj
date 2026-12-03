export module CollectOsap;

import Unownable;
import GameContext;
import Player;

export class CollectOsap : public Unownable {

  public:
    CollectOsap(int position);
    void action(GameContext &game, Player &player) override;
    ~CollectOsap() override;
};
