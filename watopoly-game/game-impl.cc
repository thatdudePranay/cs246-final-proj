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
import Square;
import TurnController;
import Square;
import Residence;
import Gym;

using namespace std;

const int ONE_PERCENT_ODD_INT = 37; // just chosen for fun lol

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

bool Game::hasRollRemaining() const {
    return turnController.rollAllowed();
}

void Game::roll(int die1, int die2) { 
    // Cannot move if there is a pending action
    if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
        addMessage("Finish the current decision first.");
        return;
    }

    if (!hasRollRemaining()) {
        addMessage("Your rolls are finished for this turn. Enter next.");
        return;
    }

    Player &current = getPlayer(getCurrentPlayerIndex());
    const int steps = die1 + die2;
    addMessage(current.getName() + " rolled " + to_string(die1) + " and " + to_string(die2) + " (" + to_string(steps) + " total).");

    // Check if they're in tims line, and deal with the logic as needed
    if (current.getInTimsLine()) {
        const int result = turnController.resolveTimsRoll(current, die1, die2);
        if (result == TurnController::TIMS_LEAVE_AND_MOVE) {
            addMessage(current.getName() + " rolled doubles and left the DC Tims Line.");
            movePlayer(current, steps);
        } else if (result == TurnController::TIMS_STAY) {
            addMessage(current.getName() + " stays in the DC Tims Line this turn.");
        }
        return;
    }

    // lets process that roll twin
    const int result = turnController.processRoll(die1, die2);
    if (result == TurnController::ROLL_GO_TO_TIMS) {
        addMessage("Three doubles in a row end the turn.");
        sendToTims(current);
    } else {
        movePlayer(current, steps);
        if (result == TurnController::ROLL_MOVE_AGAIN && hasRollRemaining()) {
            addMessage("Doubles! " + current.getName() + " gets another roll this turn.");
        }
    }
}

void Game::nextTurn() {
    // Cannot move if there is a pending action
    if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
        addMessage("Finish the current decision first.");
        return;
    }

    if (hasRollRemaining()) {
        addMessage("Enter roll before ending your turn.");
    } else {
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
        addMessage(player.getName() + " collected $" + to_string(movement.osapBonus) + " for passing Collect OSAP.");
    }

    // Set position based on the destination, get the square and do the action
    player.setPosition(movement.destination);
    Square &square = board.getSquare(movement.destination);
    addMessage(player.getName() + " landed on " + square.getName() + ".");
    square.action(*this, player);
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
    const int cashBefore = player.getCash();
    debts.requestPayment(player, amount, creditor);
    if (player.getCash() < cashBefore) {
        const string recipient = creditor == nullptr ? "the Bank" : creditor->getName();
        addMessage(player.getName() + " paid $" + to_string(amount) + " to " + recipient + ".");
    }
}

void Game::tryPayDebt() {
    Player *debtor = debts.tryPayDebt();
    if (debtor == nullptr) {
        return;
    }

    addMessage(debtor->getName() + " settled the outstanding debt.");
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

    addMessage(buyer.getName() + " bought " + offeredProperty->getName() + " for $" +
               to_string(offeredProperty->getPurchaseCost()) + ".");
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
    if (getPaymentDebtor() != nullptr) {
        addMessage("Resolve the outstanding debt before leaving the DC Tims Line.");
        return false;
    }
    if (!player.getInTimsLine()) {
        addMessage("pay and cup are only available while in the DC Tims Line.");
        return false;
    }
    if (steps < 0 && !hasRollRemaining()) {
        addMessage("Your attempt to leave Tims is over for this turn. Enter next.");
        return false;
    }

    // if they use cup seeif they can
    if (useCup) {
        if (!player.useCup()) {
            addMessage(player.getName() + " has no Roll Up the Rim cup to use.");
            return false;
        }
        addMessage(player.getName() + " used a Roll Up the Rim cup.");
    } else if (steps >= 0) {
        requestPayment(player, TIMS_FEE, nullptr);
        if (getPaymentDebtor() != nullptr) {
            // player leaves once they pay the debt
            return true;
        }
    } else {
        if (!Economy::tryPayment(player, TIMS_FEE)) {
            addMessage("You need $" + to_string(TIMS_FEE) + " to leave Tims. Try roll for doubles.");
            return false;
        }
        addMessage(player.getName() + " paid $" + to_string(TIMS_FEE) + " to leave Tims.");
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
    addMessage(player.getName() + " left the DC Tims Line.");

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

const Economy::TradeOffer &Game::getTradeOffer() const {
    return pendingTrade;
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
        addMessage(offer.recipient->getName() + " rejected the trade.");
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
        addMessage("Only academic buildings can be improved.");
        return;
    }

    // Find the current player
    Player &player = actingPlayer();
    const int cashBefore = player.getCash();

    // only do the change in improvement if allowed, if not return
    if ((action != "buy" && action != "sell") || !Economy::changeImprovement(player, *building, action == "buy")) {
        addMessage("Can't " + action + " an improvement on " + name + ".");
        return;
    }

    if (action == "buy") {
        addMessage(player.getName() + " bought an improvement on " + name + " for $" + to_string(cashBefore - player.getCash()) + ".");
    } else {
        addMessage(player.getName() + " sold an improvement on " + name + " for $" + to_string(player.getCash() - cashBefore) + ".");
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
    const int cashBefore = player.getCash();

    // check if property exists and if player can mortgage it, if cant tell em
    if (property == nullptr || !Economy::mortgage(player, *property)) {
        addMessage("Can't mortgage " + name + ".");
        return;
    }

    addMessage(player.getName() + " mortgaged " + name + " for $" + to_string(player.getCash() - cashBefore) + ".");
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
    const int cashBefore = player.getCash();

    // check if property exists and if player can unmortgage it, if cant tell em
    if (property == nullptr || !Economy::unmortgage(player, *property)) {
        addMessage("Can't unmortgage " + name + ".");
    }

    addMessage(player.getName() + " unmortgaged " + name + " for $" + to_string(cashBefore - player.getCash()) + ".");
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

    // Give messages
    addMessage(debtor->getName() + " declared bankruptcy.");
    if (creditor != nullptr) {
        addMessage(creditor->getName() + " received all of " + debtor->getName() + "'s assets, including cash, properties, and Tims cups.");
    }
    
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

const Player *Game::getPaymentCreditor() const {
    return debts.getPaymentCreditor();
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

// void Game::save(const string &filename) {
//     // if (getPaymentDebtor() != nullptr || hasPendingDecision()) {
//     //     addMessage("Finish the current decision or debt before saving.");
//     //     return;
//     // }

//     // SaveManager manager;
//     // if (manager.save(*this, filename, cout)) {
//     //     addMessage("Saved to " + filename + ".");
//     // }
//     SaveManager saveManager;

//     if (saveManager.save(*this, filename, cout)) {
//         addMessage("Game successfully saved to " + filename + ".");
//     } else {
//         addMessage("Failed to save game.");
//     }

//     refreshDisplays();


//     addMessage("Saving is disabled in this test build.");
// }
