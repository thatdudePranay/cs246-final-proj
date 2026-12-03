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
// import SaveManager;
import Square;
import TurnController;
import Square;
import Residence;
import Gym;

using namespace std;

const int ONE_PERCENT_ODD_INT = 37; // just chosen for fun lol
const int TIMS_FEE = 50;

const Economy::TuitionOffer &Game::getTuitionOffer() const {
    return pendingTuition;
}

Ownable *Game::findProperty(const string &name) {
    return board.findProperty(name);
}

// rn players{] intializes an empty vector , not a vecotr of player objects btw
Game::Game(int playerCount): board{}, players{}, turnController{}, randomGenerator{}, debts{} {}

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

void Game::refreshDisplays() {
    notifyObservers();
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
           pendingTrade.recipient != nullptr || pendingTuition.percentage >= 0 ||
           hasPendingTimsMove() || getMortgageTransfer() != nullptr;
}

Player &Game::actingPlayer() {
    if (Player *debtor = debts.getPaymentDebtor()) {
        return *debtor;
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
        addMessage("Finish the current decision first.");
        return;
    }

    // Check if turncontroller has stopped rolling jjust in case
    if (!turnController.rollAllowed()) {
        return;
    }

    Player &current = getPlayer(getCurrentPlayerIndex());
    const int steps = die1 + die2;

    // Check if they're in tims line, and deal with the logic as needed
    if (current.getInTimsLine()) {
        const int result = turnController.resolveTimsRoll(current, die1, die2);
        if (result == TurnController::TIMS_LEAVE_AND_MOVE) {
            movePlayer(current, steps);
        }
        return;
    }

    // lets process that roll twin
    const int result = turnController.processRoll(die1, die2);
    if (result == TurnController::ROLL_GO_TO_TIMS) {
        sendToTims(current);
    } else {
        movePlayer(current, steps);
    }
}

void Game::nextTurn() {
    // Cannot move if there is a pending action
    if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
        addMessage("Finish the current decision first.");
        return;
    }

    if (!turnController.rollAllowed()) {
        turnController.advanceTurn();
    }
}

void Game::movePlayer(Player &player, int steps) {
    // Calculate the movement
    const auto movement = board.calculateMovement(player.getPosition(), steps);
    if (movement.destination < 0) {
        return;
    }

    // Check for osap bonus stuff
    if (movement.osapBonus > 0) {
        awardMoney(player, movement.osapBonus);
    }

    // Set position based on the destination, get the square and do the action
    player.setPosition(movement.destination);
    board.getSquare(movement.destination).action(*this, player);
    notifyObservers(); // notify for board update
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
    debts.requestPayment(player, amount, creditor);
}

void Game::tryPayDebt() {
    Player *debtor = debts.tryPayDebt();
    if (debtor == nullptr) {
        return;
    }

    if (debtor == &getPlayer(getCurrentPlayerIndex()) &&
        turnController.getPendingTimsMove() >= 0) {
        completeTimsRelease(*debtor);
    }
    notifyObservers();
}

void Game::offerTuitionChoice(Player &player) {
    pendingTuition = Economy::quoteTuition(player, board);
}

void Game::payTuition(bool payPercentage) {
    if (pendingTuition.percentage < 0) {
        return;
    }

    // See the amount of tuiton being paid rn, and if they wanna pay in percentage or not
    const int amount = payPercentage ? pendingTuition.percentage : pendingTuition.flat;
    pendingTuition = {0, -1};
    requestPayment(getPlayer(getCurrentPlayerIndex()), amount, nullptr);
}

const Ownable *Game::getPurchaseOffer() const {
    return offeredProperty;
}

void Game::offerPurchase(int position) {
    offeredProperty = board.getOwnable(position);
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
    return board.countResidencesOwned(player);
}

int Game::countGymsOwned(const Player &player) const {
    return board.countGymsOwned(player);
}

int Game::rollDie() {
    int die = randomGenerator.randomInt(1, 6);
    return die;
}

void Game::sendToTims(Player &player) {
    player.enterTimsLine();
    turnController.stopRolling(); // Ends their turn
    addMessage(player.getName() + " has been sent to the DC Tims Line.");
}

bool Game::leaveTims(bool useCup) {
    // a nonnegative step count is the move saved after the third failed roll
    const int steps = turnController.getPendingTimsMove();
    Player &player = getPlayer(getCurrentPlayerIndex());

    // player must be in Tims and have no outstanding debt
    // wihtout a saved move, they can choose to leave only before rolling
    if (getPaymentDebtor() != nullptr || !player.getInTimsLine() ||
        (steps < 0 && !turnController.rollAllowed())) {
        return false;
    }

    // if they use cup seeif they can
    if (useCup) {
        if (!player.useCup()) {
            return false;
        }
    } else if (steps >= 0) { // on third failed roll now
        // The player must leave after the third failed roll, so an unpaid fee becomes debt
        requestPayment(player, TIMS_FEE, nullptr);
        if (getPaymentDebtor() != nullptr) {
            // player leaves once they pay the debt
            return true;
        }
    } else if (!Economy::tryPayment(player, TIMS_FEE)) {
        return false;
    }

    // releases the player and apply the saved move, if there is one
    completeTimsRelease(player);
    return true;
}

void Game::completeTimsRelease(Player &player) {
    // leave tims line, clear stuff, and also move player the pending amount
    const int steps = turnController.getPendingTimsMove();
    turnController.clearPendingTimsMove();
    player.leaveTimsLine();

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

void Game::trade(const Economy::TradeOffer &offer) {
    // Check if theres a pending decision
    if (hasPendingDecision()) {
        addMessage("Finish the current decision first.");
        return;
    }

    // Check if trade is valid, if so execute
    if (offer.offerer != &actingPlayer() || !Economy::canTrade(offer, board)) {
        addMessage("That trade is invalid.");
        return;
    }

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
        addMessage("That trade is no longer allowed.");
        return;
    }

    // accepted nice
    addMessage("Trade accepted.");
    debts.queueMortgageTransfers(transferred);
    tryPayDebt();
    notifyObservers();
}

void Game::improve(const string &name, const string &action) {
    if (hasPendingDecision() || (getPaymentDebtor() != nullptr && action == "buy")) {
        addMessage("Finish the current decision or debt first.");
        return;
    }

    // Find hte property, then cast it into academicbuilding if its one
    auto *building = dynamic_cast<AcademicBuilding *>(findProperty(name));

    // If it aint academic building tell em to choose one fuhh
    if (building == nullptr) {
        addMessage("Choose an academic building.");
        return;
    }

    // Find the current player
    Player &player = actingPlayer();

    // only do the change in improvement if allowed, if not return
    if ((action != "buy" && action != "sell") || !Economy::changeImprovement(player, *building, action == "buy")) {
        addMessage("Can't " + action + " an improvement on " + name + ".");
        return;
    }

    tryPayDebt();
    notifyObservers();
}

void Game::mortgage(const string &name) {
    if (hasPendingDecision()) {
        addMessage("Finish the current decision first.");
        return;
    }

    // Find the property, and the current player
    Ownable *property = findProperty(name);
    Player &player = actingPlayer();

    // check if property exists and if player can mortgage it, if cant tell em
    if (property == nullptr || !Economy::mortgage(player, *property)) {
        addMessage("Can't mortgage " + name + ".");
        return;
    }

    tryPayDebt();
    notifyObservers();
}

void Game::unmortgage(const string &name) {
    if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
        addMessage("Finish the current decision or debt first.");
        return;
    }

    // Find the property, and the current player
    Ownable *property = findProperty(name);
    Player &player = getPlayer(getCurrentPlayerIndex());

    // check if property exists and if player can unmortgage it, if cant tell em
    if (property == nullptr || !Economy::unmortgage(player, *property)) {
        addMessage("Can't unmortgage " + name + ".");
    }

    // if it passed then that means it properly unmortgaged too yay
}

void Game::bankrupt() {
    // cehck for pending decisions
    if (hasPendingDecision()) {
        addMessage("Finish the current decision first.");
        return;
    }

    // only the player who owes the current debt can declare bankruptcy
    Player *debtor = debts.getPaymentDebtor();
    Player *creditor = debts.getPaymentCreditor();
    if (debtor == nullptr || !Economy::canDeclareBankruptcy(*debtor, getAmountOwed())) {
        addMessage("You can declare bankruptcy only when you can't pay a debt.");
        return;
    }

    // distribute the debtor's assets and clear their pending debts and transfers
    const auto result = Economy::settleBankruptcy(*debtor, creditor, board);
    debts.clearBankruptPlayer(*debtor);

    addMessage(debtor->getName() + " declared bankruptcy.");
    const bool gameOver = isOver();
    if (debtor == &getPlayer(getCurrentPlayerIndex())) {
        // discard the current player's saved Tims move and advance if play continues
        turnController.clearPendingTimsMove();
        if (!gameOver) {
            turnController.advanceTurn();
        }
    }

    if (!gameOver) {
        // Queue mortgage transfers and properties the bank needs to auction
        debts.queueMortgageTransfers(result.mortPropTransfer);
        auctions.enqueue(result.propToAuction);

        // wait until any auctions finish before retrying payments
        if (!auctions.hasPending()) {
            tryPayDebt();
        }
    } else if (result.mortgageFees > 0) {
        // with the game over, charge the creditor's transfer fees directly
        requestPayment(*creditor, result.mortgageFees, nullptr);
    }

    // refresh the displays with the updated game state
    notifyObservers();
}

const Player *Game::getPaymentDebtor() const {
    return debts.getPaymentDebtor();
}

int Game::getAmountOwed() const {
    return debts.getAmountOwed();
}

const Ownable *Game::getMortgageTransfer() const {
    return debts.getMortgageTransfer();
}

bool Game::answerMortgageTransfer(bool unmortgageProperty) {
    if (!debts.answerMortgageTransfer(unmortgageProperty)) {
        return false;
    }

    tryPayDebt();
    notifyObservers();
    return true;
}

void Game::save(const string &filename) {
    // if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
    //     addMessage("Finish the current decision or debt before saving.");
    //     return;
    // }

    // SaveManager manager;
    // if (manager.save(*this, filename, cout)) {
    //     addMessage("Saved to " + filename + ".");
    // }

    addMessage("Saving is disabled in this test build.");
}
