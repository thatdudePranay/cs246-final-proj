module Game;

// rn players{] intializes an empty vector , not a vecotr of player objects btw
Game::Game(int playerCount): board{}, players{}, turnController{}, randomGenerator{}, economy{}, activeAuction{} {}

void Game::roll() {
    int die1 = randomGenerator.randomInt(1,6);
    int die2 = randomGenerator.randomInt(1,6);
    roll(die1, die2);
}

void Game::roll(int die1, int die2) { 
    // Handle supplied vals testing and asks turncontroller about tims and double rulls, if player m0oves call movePlayer 
}

void Game::nextTurn();
void Game::movePlayer(Player &player, int steps) {
    // update the player posn 
    // update game state
    notifyObservers(); // need to do this after all events like purchases etc
}
void Game::sendToTims(Player &player) {

}

