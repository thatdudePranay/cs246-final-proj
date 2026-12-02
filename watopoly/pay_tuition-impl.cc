module PayTuition;

import GameContext;
import Player;

Tuition::Tuition(int position) : Unownable{"Tuition", position} {}

void Tuition::action(GameContext &game, Player &player) {
    game.offerTuitionChoice(player);
}
