module Game;

import Square;
import Residence;
import Gym;

using namespace std;

const int ONE_PERCENT_ODD_INT = 37;

// rn players{] intializes an empty vector , not a vecotr of player objects btw
Game::Game(int playerCount): board{}, players{}, turnController{}, randomGenerator{}, activeAuction{} {}

void Game::addPlayer(const string &name, char piece) {
    players.push_back(make_unique<Player>(name, piece));
    turnController.addPlayer(*players.back());
}

void Game::addPlayer(const string &name, char piece, int cash, int position, int timsCups, bool inTimsLine, int turnsInTimsLine) {
    players.push_back(make_unique<Player>(name, piece, cash, position, timsCups, inTimsLine, turnsInTimsLine));
    turnController.addPlayer(*players.back());
}

const vector<unique_ptr<Player>> &Game::getPlayers() const {
    return players;
}

const Board &Game::getBoard() const {
    return board;
}
Board &Game::getBoard() {
    return board;
}

void Game::addMessage(const string &message) {
    messages.push_back(message);
}

const vector<string> &Game::getMessages() const {
    return messages;
}

void Game::clearMessages() {
    messages.clear();
}


int Game::getNumPlayers() const {
    return players.size();
}

Player &Game::getPlayer(int i) {
    return *players[i];
}

int Game::getCurrentPlayerIndex() const {
    return turnController.getCurrentPlayerIndex();
}

void Game::roll() {
    int die1 = randomGenerator.randomInt(1,6);
    int die2 = randomGenerator.randomInt(1,6);
    roll(die1, die2);
}

void Game::roll(int die1, int die2) { 
    // Handle supplied vals testing and asks turncontroller about tims and double rulls, if player m0oves call movePlayer
    
    Player &current = *players[turnController.getCurrentPlayerIndex()];
    int result = turnController.processRoll(die1, die2);

    if (result == -1) {
        // Third double roll, no movement and send to jail
        sendToTims(current); 
    } else {
        // 0 or 1, so we move and resolve the square action
        movePlayer(current, die1 + die2);
    }
}

void Game::nextTurn() {
    // Basically it'll do this:
    // 1. is the player allowed to finish? i.e. they have no more rolls required and no pending decisions
    // 2. tell TurnController using advanceTurn()

    if (turnController.rollAllowed()) {
        // Tell the user to roll and move and do whatever
        // call movePlayer
        return;
    }

    // Then here we'll have to check for pending pruchases, payments, auction turns, etc
    // do smthn like Player &current = *players[turnController.getCurrentPlayerIndex()]
    //      to get the current player object to check

    // Now we call turnController to advance the turn
    turnController.advanceTurn();
}

void Game::movePlayer(Player &player, int steps) {
    // update the player posn 
    // update game state
    // osap collection if past "go"

    // performing a given action at a square
    // Square &destination = board.getSquare(player.getPosition());
    // destination.action(*this, player);

    notifyObservers(); // need to do this after all events like purchases etc
}

void Game::sendToTims(Player &player) {
    player.enterTimsLine();

    // need to tell player
    // via turn controller that they cannot roll again this turn

}

void Game::awardMoney(Player &player, int amount) {
    player.receiveMoney(amount);
    //print with message for awarded?
}
void Game::requestPayment(Player &player, int amount) {}

int Game::randomInt(int low, int high) {
    return randomGenerator.randomInt(low, high);
}

bool Game::tryAwardCup(Player &player) {
    if(Player::getTotalTimsCups() >= 4) {
        return false;
    }
    if (randomInt(1, 100) == ONE_PERCENT_ODD_INT) {
        player.receiveCup();
        return true;
    }
    return false;
}

int Game::countResidencesOwned(const Player &player) const {
    int count = 0;

    for (int i = 0; i < board.getSize(); ++i) {
        const Square &square = board.getSquare(i);

        //casts square as a residence if it is, nullptr if it isn't
        const Residence *residence = dynamic_cast<const Residence*>(&square);
        if(residence != nullptr) {
            if (residence->getOwner() == &player) {
                ++count;
            }
        }
    }
    return count;
}

int Game::countGymsOwned(const Player &player) const {
    int count = 0;

    for (int i = 0; i < board.getSize(); ++i) {
        const Square &square = board.getSquare(i);
        const Gym *gym = dynamic_cast<const Gym*>(&square);
        if(gym != nullptr) {
            if(gym->getOwner() == &player) {
                ++count;
            }
        }
    }
    return count;
}

int Game::rollDie() {
    int die = randomGenerator.randomInt(1, 6);
    return die;
}


bool isOver() const;
string currentPlayerName() const;
string winnerName() const;

void trade(const string &name, const string &give, const string &receive);
void improve(const string &property, const string &action);
void mortgage(const string &property);
void unmortgage(const string &property);
void bankrupt();
void assets();
void all();
void save(const string &filename);
