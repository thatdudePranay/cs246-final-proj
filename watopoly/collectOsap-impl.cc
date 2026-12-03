module CollectOsap;

import GameContext;
import Player;
import Unownable;
import <string>;

CollectOsap::CollectOsap(int position) : Unownable{"Collect OSAP", position} {};

void CollectOsap::action(GameContext &game, Player &player) {
    game.awardMoney(player, OSAP_AWARD);
    game.addMessage("Collect OSAP: You received $" + std::to_string(OSAP_AWARD) + ".");
}
CollectOsap::~CollectOsap() = default;
