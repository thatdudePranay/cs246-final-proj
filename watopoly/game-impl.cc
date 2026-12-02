module Game;

import <iostream>;
import <sstream>;
import Economy;
import Ownable;
import Player;

using namespace std;

const int ONE_PERCENT_ODD_INT = 37; // just chosen for fun lol

Ownable *Game::findProperty(const string &name) {
    // Search thru the entire board and check if its name matches and that its ownable
    for (int i = 0; i < board.getSize(); ++i) {
        Square &square = board.getSquare(i);
        if (square.getName() == name) {
            return dynamic_cast<Ownable *>(&square);
        }
    }
    return nullptr;

    // if neither of those, its nullptr, also if the property being looked for is not ownable its nullptr
}

// rn players{] intializes an empty vector , not a vecotr of player objects btw
Game::Game(int playerCount): board{}, players{}, turnController{}, randomGenerator{}, activeAuction{} {}

void Game::addPlayer(const string &name, char piece) {
    players.push_back(make_unique<Player>(name, piece));
    turnController.addPlayer(*players.back());
}

void addPlayer(const string &name, char piece, int cash, int position, int timsCups, bool inTimsLine, int turnsInTimsLine) {
    players.push_back(make_unique<Player>(name, piece, cash, position, timsCups, inTimsLine, turnsInTimsLine));
    turnController.addPlayer(*players.back());
}

Board& Game::getBoard() {
    return board;
}

int Game::getNumPlayers() const {
    return players.size();
}

Player& Game::getPlayer(int i) {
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
    // Cannot move if there is a pending action
    if (offeredProperty || activeAuction || pendingTrade) {
        cout << "Finish the purchase, auction, or trade first.\n";
        return;
    }

    // Check if turncontroller has stopped rolling jjust in case
    if (!turnController.rollAllowed()) {
        return;
    }

    // Handle supplied vals testing and asks turncontroller about tims and double rulls, if player m0oves call movePlayer
    
    Player &current = *players[turnController.getCurrentPlayerIndex()];

    // Check if they're in tims line, and deal with the logic as needed
    if (current.getInTimsLine()) {
        const int result = turnController.resolveTimsRoll(current, die1, die2);
        if (result == TurnController::TIMS_LEAVE_AND_MOVE) {
            movePlayer(current, die1 + die2);
        }
        return;
    }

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
    // Cannot move if there is a pending action
    if (offeredProperty || activeAuction || pendingTrade) {
        cout << "Finish the purchase, auction, or trade first.\n";
        return;
    }

    // Basically it'll do this:
    // 1. is the player allowed to finish? i.e. they have no more rolls required and no pending decisions
    // 2. tell TurnController using advanceTurn()

    if (turnController.rollAllowed()) {
        // Tell the user to roll and move and do whatever
        // call movePlayer
        return;
    }

    // If they got 
    if (turnController.getPendingTimsMove() >= 0) {
        cout << "Pay or use a cup before ending your turn.\n";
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
    const int size = board.getSize();
    const int pos = (player.getPosition() + steps % size + size) % size;
    
    // check for osap passing, give money if so, can give multiple times
    if (steps > 0) {
        const int end = player.getPosition() + steps;
        const int passes = (end - 1) / size; // how many passes did they make 
        awardMoney(player, 200 * passes);
    }

    // check for actions

    // update game state and notify observer
    player.setPosition(pos);
    board.getSquare(pos).action(*this, player);
    notifyObservers();
}

Auction *Game::getActiveAuction() {
    return activeAuction.get();
}

void Game::finishAuction() {
    activeAuction.reset();
}

void Game::awardMoney(Player &player, int amount) {
    player.recieveMoney(amount);
    //print with message for awarded?
}
void Game::requestPayment(Player &player, int amount, Player *creditor) {
    // request and get the payment, if it works then great
    if (!Economy::tryPayment(player, amount, creditor)) {
        amountOwed = amount;
        paymentCreditor = creditor;
        cout << player.getName() << " owes $" << amount << ".\n";
    }
    
    // if it doesn't work then we need to start the bankruptcy or money raising procedure
}

const Ownable *Game::getPurchaseOffer() const {
    return offeredProperty;
}

void Game::offerPurchase(int position) {
    offeredProperty = dynamic_cast<Ownable *>(&board.getSquare(position));
}

bool Game::buyOfferedProperty() {
    // If no buyer property offered rn, return false
    if (offeredProperty == nullptr) {
        return false;
    }

    // Find the buyer, then have em buy it via economy, if they cant return false
    Player &buyer = getPlayer(getCurrentPlayerIndex());
    if (!Economy::buyProperty(buyer, *offeredProperty, offeredProperty->getPurchaseCost())) {
        return false;
    }

    // it all worked, so no more property offered as its bought, return true
    offeredProperty = nullptr;
    return true;
}

void Game::declineOfferedProperty() {
    // If theres not property to decline, just leave
    if (offeredProperty == nullptr) {
        return;
    }

    // Now lets begin auction stuff, find all possible bidders (aka not bankreuopt)
    vector<Player *> bidders;
    for (const auto &player : players) {
        if (!player->getBankrupt()) {
            bidders.push_back(player.get());
        }
    }

    // Make unqiue ptr of an auction, set activeAuction to that
    // Aka begin auction process, then make it so no offering 
    activeAuction = make_unique<Auction>(*offeredProperty, bidders);
    offeredProperty = nullptr;
}

int Game::randomInt(int low, int high) {
    return randomGenerator.randomInt(low, high);
}

bool Game::tryAwardCup(Player &player) {
    if(Player::getTotalTimsCups() >= 4) {
        return false;
    }
    if (randomInt(1, 100) == ONE_PERCENT_ODD_INT) {
        return player.receiveCup();
    }
    return false;
}

int Game::countResidencesOwned(const Player &player) const {

    int count = 0;
    for (int i = 0; i < board.getSize(); ++i) {
        const Square &square = board.getSquare(i);

        //casts square as a residence if it is, nullptr if it isn't
        const Residence *res = dynamic_cast<const Residence*>(&square);
        if(res != nullptr) {
            if(res->getOwner() == &player) {
                count++;
            }
        }
    }
    return count;
}

int Game::countGymsOwned(const Player &player) const {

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

void Game::sendToTims(Player &player) {
    player.enterTimsLine();
    turnController.stopRolling(); // Ends their turn
}

bool Game::leaveTims(bool useCup) {
    // Get the steps they're bout to move
    const int steps = turnController.getPendingTimsMove();

    // Wats the current player, and are they in the timsline rn
    Player &player = getPlayer(getCurrentPlayerIndex());
    if (!player.getInTimsLine() || (steps < 0 && !turnController.rollAllowed())) {
        return false;
    }

    // can they leave? yes if they wanna usecup and has a cup, if not usecup then they can try paying
    const bool canLeave = useCup ? player.useCup() : Economy::tryPayment(player, 50);
    
    // if they still cant leave, then they cant (return false)
    if (!canLeave) {
        return false;
        // maybe start bankruptcy procedure here/raising capital procedure
    }

    // It all works so leave timsline, clear their stuff, and move em
    player.leaveTimsLine();
    if (steps >= 0) {
        turnController.clearPendingTimsMove();
        movePlayer(player, steps);
    }
    return true;
}

bool Game::hasPendingTimsMove() const {
    return turnController.getPendingTimsMove() >= 0;
}

bool Game::isOver() const {
    int remaining = 0;
    
    // Find all remaining players
    for (const auto &player : players) {
        if (!player->getBankrupt()) {
            ++remaining;
        }
    }

    // If only 1 remains, they are king
    return remaining == 1;
}

// Get the current player from turncontroller 
string Game::currentPlayerName() const {
    return players[getCurrentPlayerIndex()]->getName();
}

string Game::winnerName() const {
    // No winner name yet, emptyyyy
    if (!isOver()) {
        return "";
    }

    // Game's over, so go find the the singular non bankrupt person's name
    for (const auto &player : players) {
        if (!player->getBankrupt()) {
            return player->getName();
        }
    }

    // Doesn't exist, return empty again
    return "";
}

void Game::trade(const string &name, const string &give, const string &receive) {
    // Check if theres pending stuff rn
    if (offeredProperty || activeAuction || pendingTrade || hasPendingTimsMove()) {
        cout << "Finish the current decision first.\n";
        return;
    }

    // find the properties and see if its valid trade given # of prropersties
    Ownable *given = findProperty(give);
    Ownable *wanted = findProperty(receive);
    if (given == nullptr && wanted == nullptr) {
        cout << "A trade needs at least one property.\n";
        return;
    }

    // see how much cash is being offered
    int cash = 0;
    if (given == nullptr || wanted == nullptr) {
        istringstream amount{given == nullptr ? give : receive};
        if (!(amount >> cash) || !amount.eof() || cash < 0) {
            cout << "Enter a property name or a nonnegative cash amount.\n";
            return;
        }
    }

    // loop thru the players and find the recipient
    Player *recipient = nullptr;
    for (const auto &player : players) {
        if (player->getName() == name) {
            recipient = player.get();
            break;
        }
    }
    if (recipient == nullptr) {
        cout << "No player named " << name << ".\n";
        return;
    }

    // create a trade offer, if any error then tell
    Player &current = getPlayer(getCurrentPlayerIndex());
    const Economy::TradeOffer offer{&current, recipient, given, wanted, cash};
    if (const char *error = Economy::tradeError(offer, board)) {
        cout << error << '\n';
        return;
    }

    // set current pentding trade to this offer
    pendingTrade = offer;
}

const Player *Game::getTradeRecipient() const {
    // return who the recipient is, if it exists
    return pendingTrade ? pendingTrade->recipient : nullptr;
}

void Game::answerTrade(bool accept) {
    // if theres isn't a pending trade no need
    if (!pendingTrade) {
        return;
    }

    // if they didnt accept then leave
    const Economy::TradeOffer offer = *pendingTrade;
    pendingTrade.reset();
    if (!accept) {
        return;
    }

    // if accepted then try to apply it
    if (!Economy::applyTrade(offer, board)) {
        cout << "That trade is no longer allowed.\n";
        return;
    }

    // accepted nice
    cout << "Trade accepted.\n";
    notifyObservers();
}

void Game::improve(const string &property, const string &action) {
    // Find hte property, then cast it into academicbuilding if its one
    auto *building = dynamic_cast<AcademicBuilding *>(findProperty(name));

    // If it aint academic building tell em to choose one fuhh
    if (building == nullptr) {
        cout << "Choose an academic building.\n";
        return;
    }

    // Find the current player
    Player &player = getPlayer(getCurrentPlayerIndex());
    bool success = false;

    // If they want to buy improvement then try it, if they want to sell then try it
    if (action == "buy") {
        success = Economy::buyImprovement(player, *building, board);
    } else if (action == "sell") {
        success = Economy::sellImprovement(player, *building);
    }

    // Try to see if it worked
    if (!success) {
        cout << "Can't " << action << " an improvement on " << name << ".\n";
    }
}

void Game::mortgage(const string &property) {
    // Find the property, and the current player
    Ownable *property = findProperty(name);
    Player &player = getPlayer(getCurrentPlayerIndex());

    // check if property exists and if player can mortgage it, if cant tell em
    if (property == nullptr || !Economy::mortgage(player, *property)) {
        cout << "Can't mortgage " << name << ".\n";
    }

    // if it passed then that means it properly mortgaged too yay
}

void Game::unmortgage(const string &property) {
    // Find the property, and the current player
    Ownable *property = findProperty(name);
    Player &player = getPlayer(getCurrentPlayerIndex());

    // check if property exists and if player can unmortgage it, if cant tell em
    if (property == nullptr || !Economy::unmortgage(player, *property)) {
        cout << "Can't unmortgage " << name << ".\n";
    }

    // if it passed then that means it properly unmortgaged too yay
}

void Game::bankrupt();

void Game::printAssets(const Player &player) const {
    const Player &player = getPlayer(getCurrentPlayerIndex());
    cout << player.getName() << " has $" << player.getCash() << ".\n";

    for (const Ownable *property : Economy::getOwnedProperties(player, board)) {
        cout << "  " << property->getName() << '\n';
    }
}

void Game::assets() {
    printAssets(getPlayer(getCurrentPlayerIndex()));
}

void Game::all() {
    for (const auto &player : players) {
        printAssets(*player);
    }
}

void Game::save(const string &filename) {
    SaveManager manager;
    if (manager.save(*this, filename, cout)) {
        cout << "Saved to " << filename << ".\n";
    }
}
