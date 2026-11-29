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
    // osap collection if past "go"

    // performing a given action at a square
    // Square &destination = board.getSquare(player.getPosition());
    // destination.action(*this, player);

    notifyObservers(); // need to do this after all events like purchases etc
}
void Game::sendToTims(Player &player) {}

void Game::awardMoney(Player &player, int amount) {}
void Game::requestPayment(Player &player, int amount) {}

