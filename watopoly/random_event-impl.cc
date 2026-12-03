module RandomEvent;
import <string>;
import <iostream>;
import <string>;
import GameContext;
import Player;
import Unownable;

using namespace std;

const int ONE_PERCENT_ODD_INT = 37;

RandomEvent::RandomEvent(const string &name, int position) : Unownable{name, position} {}

void RandomEvent::action(GameContext &game, Player &player) {
    if(game.tryAwardCup(player)) {
        game.addMessage("You won a Roll Up the Rim Cup!");
        return;
    }
    executeEvent(game, player);
}
