module Game;

import <algorithm>;
import <iostream>;
import <memory>;
import <sstream>;
import <string>;
import <utility>;
import <vector>;
import AcademicBuilding;
import Auction;
import Board;
import Economy;
import Gym;
import Ownable;
import Player;
import Residence;
import SaveManager;
import Square;
import TurnController;
import Square;
import Residence;
import Gym;

using namespace std;

const int ONE_PERCENT_ODD_INT = 37; // just chosen for fun lol
const int TIMS_FEE = 50;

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
Game::Game(int playerCount): board{}, players{}, turnController{}, randomGenerator{} {}

void Game::addPlayer(const string &name, char piece) {
    players.push_back(make_unique<Player>(name, piece));
    turnController.addPlayer(*players.back());
    auctions.addPlayer(*players.back());
}

void Game::addPlayer(const string &name, char piece, int cash, int position, int timsCups, bool inTimsLine, int turnsInTimsLine) {
    players.push_back(make_unique<Player>(name, piece, cash, position, timsCups, inTimsLine, turnsInTimsLine));
    turnController.addPlayer(*players.back());
    auctions.addPlayer(*players.back());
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

bool Game::hasPendingDecision() const {
    return auctions.hasPending() || offeredProperty != nullptr ||
           pendingTrade.recipient != nullptr || pendingTuition >= 0 ||
           hasPendingTimsMove() || getMortgageTransfer() != nullptr;
}

Player &Game::actingPlayer() {
    if (Player *debtor = mortgageFeeDebtor()) {
        return *debtor;
    }
    if (paymentDebtor != nullptr) {
        return *paymentDebtor;
    }
    return getPlayer(getCurrentPlayerIndex());
}

void Game::roll() {
    int die1 = randomGenerator.randomInt(1,6);
    int die2 = randomGenerator.randomInt(1,6);
    roll(die1, die2);
}

void Game::roll(int die1, int die2) { 
    // Cannot move if there is a pending action
    if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
        cout << "Finish the current decision first.\n";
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
    if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
        cout << "Finish the current decision first.\n";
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
    return auctions.getActive();
}

void Game::finishAuction() {
    auctions.finish();
    if (!auctions.hasPending()) {
        tryPayDebt();
    }
}

void Game::awardMoney(Player &player, int amount) {
    if (amount < 0) {
        requestPayment(player, -amount, nullptr);
    } else {
        player.receiveMoney(amount);
    }
}

void Game::requestPayment(Player &player, int amount, Player *creditor) {
    if (paymentDebtor == nullptr && !Economy::tryPayment(player, amount, creditor)) {
        paymentDebtor = &player;
        paymentCreditor = creditor;
        amountOwed = amount;
    }
}

void Game::tryPayDebt() {
    while (!mortgageTransfers.empty()) {
        const auto &[property, recipient] = mortgageTransfers.front();
        if (!mortgageFeePaid &&
            !Economy::tryPayment(*recipient, Economy::mortgageFee(*property))) {
            return;
        }

        if (property->getOwner() == recipient && property->isMortgaged()) {
            mortgageFeePaid = true;
            return;
        }

        // The fee is due even if the recipient has since traded the property away.
        mortgageTransfers.erase(mortgageTransfers.begin());
        mortgageFeePaid = false;
    }

    Player *debtor = paymentDebtor;
    if (debtor == nullptr || !Economy::tryPayment(*debtor, amountOwed, paymentCreditor)) {
        return;
    }

    paymentDebtor = nullptr;
    paymentCreditor = nullptr;
    amountOwed = 0;

    if (debtor == &getPlayer(getCurrentPlayerIndex()) &&
        turnController.getPendingTimsMove() >= 0) {
        completeTimsRelease(*debtor);
    }
    notifyObservers();
}

void Game::offerTuitionChoice(Player &player) {
    pendingTuition = Economy::calculateNetWorth(player, board) / 10;
}

void Game::payTuition(bool payPercentage) {
    if (pendingTuition < 0) {
        return;
    }

    // See the amount of tuiton being paid rn, and if they wanna pay in percentage or not
    int amount;
    if (payPercentage) {
        amount = pendingTuition;
    } else {
        amount = FLAT_TUITION;
    }

    // apply it
    pendingTuition = -1;
    requestPayment(getPlayer(getCurrentPlayerIndex()), amount, nullptr);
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

    auctions.enqueue({offeredProperty});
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

void Game::sendToTims(Player &player) {
    player.enterTimsLine();
    turnController.stopRolling(); // Ends their turn
}

bool Game::leaveTims(bool useCup) {
    const int steps = turnController.getPendingTimsMove();
    Player &player = getPlayer(getCurrentPlayerIndex());
    if (getPaymentDebtor() != nullptr || !player.getInTimsLine() ||
        (steps < 0 && !turnController.rollAllowed())) {
        return false;
    }

    if (useCup) {
        if (!player.useCup()) {
            return false;
        }
    } else if (steps >= 0) {
        requestPayment(player, TIMS_FEE, nullptr);
        if (paymentDebtor != nullptr) {
            return true;
        }
    } else if (!Economy::tryPayment(player, TIMS_FEE)) {
        return false;
    }

    completeTimsRelease(player);
    return true;
}

void Game::completeTimsRelease(Player &player) {
    const int steps = turnController.releaseFromTims(player);
    if (steps >= 0) {
        movePlayer(player, steps);
    }
}

bool Game::hasPendingTimsMove() const {
    return getPaymentDebtor() == nullptr && turnController.getPendingTimsMove() >= 0;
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
    if (hasPendingDecision()) {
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
    Player &current = actingPlayer();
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
    return pendingTrade.recipient;
}

void Game::answerTrade(bool accept) {
    // if theres isn't a pending trade no need
    if (pendingTrade.recipient == nullptr) {
        return;
    }

    // if they didnt accept then leave
    const Economy::TradeOffer offer = pendingTrade;
    pendingTrade = {};
    if (!accept) {
        return;
    }

    // if accepted then try to apply it
    vector<Ownable *> transferred;
    if (!Economy::applyTrade(offer, board, transferred)) {
        cout << "That trade is no longer allowed.\n";
        return;
    }

    // accepted nice
    cout << "Trade accepted.\n";
    queueMortgageTransfers(transferred);
    tryPayDebt();
    notifyObservers();
}

void Game::improve(const string &name, const string &action) {
    if (hasPendingDecision() || (getPaymentDebtor() != nullptr && action == "buy")) {
        cout << "Finish the current decision or debt first.\n";
        return;
    }

    // Find hte property, then cast it into academicbuilding if its one
    auto *building = dynamic_cast<AcademicBuilding *>(findProperty(name));

    // If it aint academic building tell em to choose one fuhh
    if (building == nullptr) {
        cout << "Choose an academic building.\n";
        return;
    }

    // Find the current player
    Player &player = actingPlayer();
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
        return;
    }
    tryPayDebt();
    notifyObservers();
}

void Game::mortgage(const string &name) {
    if (hasPendingDecision()) {
        cout << "Finish the current decision first.\n";
        return;
    }

    // Find the property, and the current player
    Ownable *property = findProperty(name);
    Player &player = actingPlayer();

    // check if property exists and if player can mortgage it, if cant tell em
    if (property == nullptr || !Economy::mortgage(player, *property)) {
        cout << "Can't mortgage " << name << ".\n";
        return;
    }

    tryPayDebt();
    notifyObservers();
}

void Game::unmortgage(const string &name) {
    if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
        cout << "Finish the current decision or debt first.\n";
        return;
    }

    // Find the property, and the current player
    Ownable *property = findProperty(name);
    Player &player = getPlayer(getCurrentPlayerIndex());

    // check if property exists and if player can unmortgage it, if cant tell em
    if (property == nullptr || !Economy::unmortgage(player, *property)) {
        cout << "Can't unmortgage " << name << ".\n";
    }

    // if it passed then that means it properly unmortgaged too yay
}

void Game::bankrupt() {
    if (hasPendingDecision()) {
        cout << "Finish the current decision first.\n";
        return;
    }

    Player *debtor = mortgageFeeDebtor();
    Player *creditor = nullptr;
    if (debtor == nullptr) {
        debtor = paymentDebtor;
        creditor = paymentCreditor;
    }
    if (debtor == nullptr || debtor->getCash() >= getAmountOwed()) {
        cout << "You can declare bankruptcy only when you can't pay a debt.\n";
        return;
    }

    const auto result = Economy::settleBankruptcy(*debtor, creditor, board);
    if (paymentDebtor == debtor) {
        paymentDebtor = nullptr;
        paymentCreditor = nullptr;
        amountOwed = 0;
    } else if (paymentCreditor == debtor) {
        paymentCreditor = nullptr;
    }
    mortgageTransfers.erase(
        remove_if(mortgageTransfers.begin(), mortgageTransfers.end(),
                  [debtor](const auto &transfer) { return transfer.second == debtor; }),
        mortgageTransfers.end());

    cout << debtor->getName() << " declared bankruptcy.\n";
    const bool gameOver = isOver();
    if (debtor == &getPlayer(getCurrentPlayerIndex())) {
        turnController.clearPendingTimsMove();
        if (!gameOver) {
            turnController.advanceTurn();
        }
    }

    if (!gameOver) {
        queueMortgageTransfers(result.mortPropTransfer);
        auctions.enqueue(result.propToAuction);
        if (!auctions.hasPending()) {
            tryPayDebt();
        }
    } else if (result.mortgageFees > 0) {
        requestPayment(*creditor, result.mortgageFees, nullptr);
    }
    notifyObservers();
}

Player *Game::mortgageFeeDebtor() const {
    if (mortgageTransfers.empty() || mortgageFeePaid) {
        return nullptr;
    }
    return mortgageTransfers.front().second;
}

const Player *Game::getPaymentDebtor() const {
    if (const Player *recipient = mortgageFeeDebtor()) {
        return recipient;
    }
    return paymentDebtor;
}

int Game::getAmountOwed() const {
    if (mortgageFeeDebtor() != nullptr) {
        return Economy::mortgageFee(*mortgageTransfers.front().first);
    }
    return amountOwed;
}

void Game::queueMortgageTransfers(const vector<Ownable *> &properties) {
    for (Ownable *property : properties) {
        mortgageTransfers.push_back({property, property->getOwner()});
    }
}

const Ownable *Game::getMortgageTransfer() const {
    if (!mortgageFeePaid || mortgageTransfers.empty()) {
        return nullptr;
    }
    return mortgageTransfers.front().first;
}

bool Game::answerMortgageTransfer(bool unmortgageProperty) {
    if (getMortgageTransfer() == nullptr) {
        return false;
    }

    const auto &[property, recipient] = mortgageTransfers.front();
    if (unmortgageProperty && !Economy::unmortgage(*recipient, *property, true)) {
        return false;
    }

    mortgageTransfers.erase(mortgageTransfers.begin());
    mortgageFeePaid = false;
    tryPayDebt();
    notifyObservers();
    return true;
}

void Game::printAssets(const Player &player) const {
    cout << player.getName() << " has $" << player.getCash() << ".\n";

    for (const Ownable *property : Economy::getOwnedProperties(player, board)) {
        cout << "  " << property->getName() << '\n';
    }
}

void Game::assets() {
    printAssets(actingPlayer());
}

void Game::all() {
    for (const auto &player : players) {
        printAssets(*player);
    }
}

void Game::save(const string &filename) {
    if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
        cout << "Finish the current decision or debt before saving.\n";
        return;
    }

    SaveManager manager;
    if (manager.save(*this, filename, cout)) {
        cout << "Saved to " << filename << ".\n";
    }
}
