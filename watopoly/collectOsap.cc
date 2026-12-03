export module CollectOsap;

import Unownable;
import GameContext;
import Player;

export const int OSAP_AWARD = 200;

export class CollectOsap : public Unownable {

  public:
    CollectOsap(int position);
    void action(GameContext &game, Player &player) override;
    ~CollectOsap() override;
};
