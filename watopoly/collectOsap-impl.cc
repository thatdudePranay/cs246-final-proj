module CollectOsap;

import GameContext;
import Player;
import Unownable;

CollectOsap::CollectOsap(int position) : Unownable{"Collect OSAP", position} {};

void CollectOsap::action(GameContext &game, Player &player) {
    game.awardMoney(player, OSAP_AWARD);
}
CollectOsap::~CollectOsap() = default;
