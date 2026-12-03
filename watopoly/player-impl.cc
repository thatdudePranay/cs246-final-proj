module Player;
import <string>;
import <utility>;

using namespace std;

const int TIMSLINEPOS = 10;

Player::Player(const string& name, char piece): name{name}, piece{piece}, 
    cash{1500}, position{0}, timsCups{0}, 
    inTimsLine{false}, turnsInTimsLine{0}, bankrupt{false} {}

// constructor for when we load a game up woot woot
Player::Player(const string& name, char piece, Money cash, int position,
    int timsCups, bool inTimsLine, int turnsInTimsLine): name{name}, piece{piece},
    cash{cash}, position{position}, timsCups{timsCups},
    inTimsLine{inTimsLine}, turnsInTimsLine{turnsInTimsLine}, bankrupt{false} {
    totalTimsCups += timsCups;
}

Player::~Player() {
    totalTimsCups -= timsCups;
}

const string &Player::getName() const {return name;}
char Player::getPiece() const {return piece;}
Money Player::getCash() const {return cash;}
int Player::getPosition() const {return position;}
int Player::getTimsCups() const {return timsCups;}
bool Player::getInTimsLine() const {return inTimsLine;}
int Player::getTurnsInTimsLine() const {return turnsInTimsLine;}
bool Player::getBankrupt() const {return bankrupt;}
int Player::getTotalTimsCups() {return totalTimsCups;}

void Player::setPosition(int newPosition) {position = newPosition;}
void Player::receiveMoney(Money amount) {cash += amount;}
bool Player::payMoney(Money amount) {
    if (amount < 0 || amount > cash) return false;
    cash -= amount;
    return true;
}
void Player::setBankrupt(bool status) {bankrupt = status;}

bool Player::receiveCup() {
    if (totalTimsCups >= MAX_TIMS_CUPS) return false;
    timsCups++; 
    totalTimsCups++;
    return true;
}

bool Player::useCup() {
    if (timsCups == 0) return false;
    timsCups--;
    totalTimsCups--;
    return true;
}

void Player::enterTimsLine() {
    position = TIMSLINEPOS;
    inTimsLine = true;
    turnsInTimsLine = 0;
}

void Player::recordFailedTimsRoll() {
    ++turnsInTimsLine;
}

void Player::leaveTimsLine() {
    inTimsLine = false;
    turnsInTimsLine = 0;
}

// Needs to be implemented after board is made
// int calculateNetWorth(const Board& board) const;
