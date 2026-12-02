module RandomEvent;

import <iostream>;
import <string>;
import GameContext;
import Player;
import Unownable;

using namespace std;

const int ONE_PERCENT_ODD_INT = 37;

RandomEvent::RandomEvent(const string &name, int position) : Unownable{name, position} {}

void RandomEvent::action(GameContext &game, Player &player) {
    if (Player::getTotalTimsCups() < MAX_TIMS_CUPS &&
        game.randomInt(1, 100) == ONE_PERCENT_ODD_INT && player.receiveCup()) {
        cout << "You won a Roll Up the Rim Cup! (Get Out of DC Tims Line for FREE)" << endl;
        return;
    }
    executeEvent(game, player);
}
