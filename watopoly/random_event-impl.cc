module RandomEvent;
import <string>;

RandomEvent::RandomEvent(const std::string &name, int position) : Unownable{name, position} {}

void RandomEvent::action(GameContext &game, Player &player) {
    if(game.tryAwardCup(player)) {
        game.addMessage("You won a Roll Up the Rim Cup!");
        return;
        //maybe msg to say they got a cup from odds
    }
    executeEvent(game, player);
}
