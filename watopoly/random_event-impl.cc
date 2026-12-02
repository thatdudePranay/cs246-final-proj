module RandomEvent;

RandomEvent::RandomEvent(const string &name, int position) : Unownable{name, position} {}

void RandomEvent::action(GameContext &game, Player &player) {
    if(game.tryAwardCup(player)) {
        cout << "You won a Roll Up the Rim Cup! (Get Out of DC Tims Line for FREE)" << endl;
        return;
        //maybe msg to say they got a cup from odds
    }
    executeEvent(game, player);
}
