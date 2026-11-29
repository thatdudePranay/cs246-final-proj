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

int Game::countResidencesOwned(const Player &player) {

    int count = 0;
    for (int i = 0; i < board.getSize(); ++i) {
        const Square &square = board.getSquare(i);

        //casts square as a residence if it is, nullptr if it isn't
        const Residence *res = dynamic_cast<const Residence*>(&square);
        if(residence != nullptr) {
            if(residence->getOwner() == &player) {
                count++;
            }
        }
    }
    return count;
}

int Game::countGymsOwned(const Player &player) {

    int count = 0;
    for (int i = 0; i < board.getSize(); ++i) {
        const Square &square = board.getSquare(i);
        const Gym &gym = dynamic_cast<const Gym*>(&square);
        if(gym != nullptr) {
            if(gym->getOwner() == &player) {
                count++;
            }
        }
    }
    return count;
}

int Game::rollDie() {
    int die = randomGenerator.randomInt(1, 6);
    return die;
}
