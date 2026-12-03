module SLC;

import GameContext;
import Player;
import RandomEvent;

// Random ints we chose for fun lol
const int ODDS_LOWER_BOUND = 1;
const int ODDS_UPPER_BOUND = 24;

const int BACK_THREE_THRESHOLD = 3;
const int BACK_TWO_THRESHOLD = 7;
const int BACK_ONE_THRESHOLD = 11;
const int FORWARD_ONE_THRESHOLD = 14;
const int FORWARD_TWO_THRESHOLD = 18;
const int FORWARD_THREE_THRESHOLD = 22;
const int GO_TO_TIMS_OUTCOME = 23;
const int COLLECT_OSAP = 24;

SLC::SLC(int position) : RandomEvent{"SLC", position} {};
void SLC::executeEvent(GameContext &game, Player &player) {
    int outcome = game.randomInt(ODDS_LOWER_BOUND, ODDS_UPPER_BOUND);

    if (outcome <= BACK_THREE_THRESHOLD) {
        game.addMessage("SLC: Move back 3 squares.");
        // like such for all messages below etc
        game.movePlayer(player, -3);
    } else if (outcome <= BACK_TWO_THRESHOLD) {
        game.addMessage("SLC: Move back 2 squares.");
        game.movePlayer(player, -2);
    } else if (outcome <= BACK_ONE_THRESHOLD) {
        game.addMessage("SLC: Move back 1 square.");
        game.movePlayer(player, -1);
    } else if (outcome <= FORWARD_ONE_THRESHOLD) {
        game.addMessage("SLC: Move forward 1 square.");
        game.movePlayer(player, 1);
    } else if (outcome <= FORWARD_TWO_THRESHOLD) {
        game.addMessage("SLC: Move forward 2 squares.");
        game.movePlayer(player, 2);
    } else if (outcome <= FORWARD_THREE_THRESHOLD) {
        game.addMessage("SLC: Move forward 3 squares.");
        game.movePlayer(player, 3);
    } else if (outcome <= GO_TO_TIMS_OUTCOME) {
        // game.addMessage("SLC: Sent to DC Tims Line.");
        game.sendToTims(player); // this has a message alraedy
    } else if (outcome <= COLLECT_OSAP) {
        game.addMessage("SLC: Sent to OSAP Collection.");
        game.movePlayer(player, -player.getPosition());
    }
}
