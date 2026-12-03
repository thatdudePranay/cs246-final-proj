module Economy;

import <limits>;
import <vector>;
import AcademicBuilding;
import Board;
import Monopoly;
import Ownable;
import Player;
import Square;

using namespace std;

const int FLAT_TUITION = 300;
const int TUITION_PERCENT_DIVISOR = 10;

/*
SYNTAX TO CHECK IF A GIVEN PROPERTY'S MONOPOLY'S PROPERTIES ALL HAVE SAME OWNER
if (!building.getMonopoly()->isOwnedBy(player)) {
    cout << "You must own the entire monopoly!" << endl;
    return;
}*/

bool Economy::tryPayment(Player &payer, int amount, Player *creditor) {
    if (amount < 0 || (creditor != nullptr &&
                      amount > numeric_limits<int>::max() - creditor->getCash())) {
        return false;
    }
    // If you cannot pay, return false, caller will begin bankruptcy procedure
    if (!payer.payMoney(amount)) {
        return false;
    }

    // Else they can pay, so check who it goes to
    if (creditor == nullptr) {
        return true;
    } else {
        creditor->receiveMoney(amount);
        return true; 
    }
}

bool Economy::buyProperty(Player &buyer, Ownable &property, int price) {
    // Already owned
    if (property.getOwner() != nullptr) { return false; }

    // Player canont afford
    if (!buyer.payMoney(price)) { return false; }

    // Else continue
    property.setOwner(&buyer);
    return true;
}

int Economy::mortgageFee(const Ownable &property) {
    return property.getPurchaseCost() / 10; // 10% is fee
}

bool Economy::mortgage(Player &owner, Ownable &property) {
    // Check if it has improvements (first cast into if its a academic building thing)
    const AcademicBuilding *building = dynamic_cast<const AcademicBuilding *>(&property);

    // This property cannot be mortgaged yet cuz it has improvements 
    if (building != nullptr && building->getImprovements() > 0) { return false; }

    // Not owned by right person
    if (property.getOwner() != &owner) { return false; }

    // Already mortgage
    if (property.isMortgaged()) { return false; }

    // Else it works
    property.setMortgaged(true);
    owner.receiveMoney(property.getPurchaseCost() / 2);
    return true;
}

bool Economy::unmortgage(Player &owner, Ownable &property, bool immediatelyAfterTransfer) {
    // If the property aint owned by proper dude, or is nots mortgaged
    if (property.getOwner() != &owner || !property.isMortgaged()) {
        return false;
    }

    int unmortgageCost = property.getPurchaseCost() / 2; // 50% base cost
    if (!immediatelyAfterTransfer) {
        unmortgageCost += mortgageFee(property);
    }
    
    // If u cant pay
    if (!owner.payMoney(unmortgageCost)) {
        return false;
    }

    property.setMortgaged(false);
    return true;
}

int Economy::processMortgageTransfer(Player &recipient, Ownable &property, bool feePaid) {
    if (!feePaid && !tryPayment(recipient, mortgageFee(property))) {
        return MORTGAGE_TRANSFER_NEEDS_PAYMENT;
    }

    if (property.getOwner() == &recipient && property.isMortgaged()) {
        return MORTGAGE_TRANSFER_OFFER_UNMORTGAGE;
    }

    return MORTGAGE_TRANSFER_COMPLETE;
}

static bool buyImprovement(Player &owner, AcademicBuilding &building) {
    // Not owned by you
    if (building.getOwner() != &owner) { return false; }

    // Is currently mortgaged
    if (building.isMortgaged() == true) { return false; }

    // Have you already maxed out improvements
    if (building.getImprovements() >= 5) { return false; }

    const Monopoly *monopoly = building.getMonopoly();
    if (monopoly == nullptr || !monopoly->isOwnedBy(owner)) {
        return false;
    }

    // Can't afford the improvement
    if (!owner.payMoney(building.getImprovementCost())) { return false; }


    // Else you can improve
    building.buildImprovement();
    return true;
}

static bool sellImprovement(Player &owner, AcademicBuilding &building) {
    // Not owned by you
    if (building.getOwner() != &owner) { return false; }

    // Is currently mortgaged
    if (building.isMortgaged() == true) { return false; }

    // No improvements to sell
    if (building.getImprovements() <= 0) { return false; }

    // Else you can sell improvement
    building.sellImprovement();
    owner.receiveMoney(building.getImprovementCost() / 2);
    return true;
}

bool Economy::changeImprovement(Player &owner, Ownable &property, bool buy) {
    // check if its an improbvable building, then do the change
    auto *building = dynamic_cast<AcademicBuilding *>(&property);
    if (building == nullptr) {
        return false;
    }
    if (buy) {
        return buyImprovement(owner, *building);
    }
    return sellImprovement(owner, *building);
}

bool Economy::canTradeBuilding(const Ownable &property, const Board &board) {
    // Check if its an academicbuilding and if it has improvements
    const auto *building = dynamic_cast<const AcademicBuilding *>(&property);
    if (building == nullptr) {
        return true;
    }
    if (building->getImprovements() > 0) {
        return false;
    }

    // check for monopol,y
    const auto *monopoly = building->getMonopoly();
    if (monopoly == nullptr) {
        return true;
    }

    // iterate thru and find all boardings in monopoly and see if any got upgrades
    for (int i = 0; i < board.getSize(); ++i) {
        const auto *member = dynamic_cast<const AcademicBuilding *>(&board.getSquare(i));
        if (member != nullptr && member->getMonopoly() == monopoly &&
            member->getImprovements() > 0) {
            return false;
        }
    }
    return true;
}

bool Economy::canTradePropertyForCash(Player &seller, Player &buyer, Ownable &property, int price, const Board &board) {
    if (&seller == &buyer || seller.getBankrupt() || buyer.getBankrupt()) {
        return false;
    }

    return property.getOwner() == &seller &&
           price >= 0 && buyer.getCash() >= price &&
           price <= numeric_limits<int>::max() - seller.getCash() &&
           canTradeBuilding(property, board);
}

bool Economy::canSwapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board) {
    if (&first == &second || first.getBankrupt() || second.getBankrupt()) {
        return false;
    }

    return firstProp.getOwner() == &first && secondProp.getOwner() == &second &&
        canTradeBuilding(firstProp, board) && canTradeBuilding(secondProp, board);
}

// check if the trade is allowed in general
bool Economy::canTrade(const TradeOffer &offer, const Board &board) {
    if (offer.offerer == nullptr || offer.recipient == nullptr ||
        (offer.give == nullptr && offer.receive == nullptr)) {
        return false;
    }
    Player &offerer = *offer.offerer;
    Player &recipient = *offer.recipient;
    if (offer.give == nullptr) {
        return canTradePropertyForCash(recipient, offerer, *offer.receive, offer.cash, board);
    }
    if (offer.receive == nullptr) {
        return canTradePropertyForCash(offerer, recipient, *offer.give, offer.cash, board);
    }
    return canSwapProperties(offerer, *offer.give, recipient, *offer.receive, board);
}

// apply the trade offer
bool Economy::applyTrade(const TradeOffer &offer, const Board &board,
                         vector<Ownable *> &mortgagedTransfers) {
    // see if theres any errors with the offer
    if (!canTrade(offer, board)) {
        return false;
    }

    // look at the offeerer and recipient
    Player &offerer = *offer.offerer;
    Player &recipient = *offer.recipient;

    // determine and execute which trade type it is
    if (offer.give == nullptr) {
        tradePropertyForCash(recipient, offerer, *offer.receive, offer.cash, board);
    } else if (offer.receive == nullptr) {
        tradePropertyForCash(offerer, recipient, *offer.give, offer.cash, board);
    } else {
        swapProperties(offerer, *offer.give, recipient, *offer.receive, board);
    }

    if (offer.give != nullptr && offer.give->isMortgaged()) {
        mortgagedTransfers.push_back(offer.give);
    }
    if (offer.receive != nullptr && offer.receive->isMortgaged()) {
        mortgagedTransfers.push_back(offer.receive);
    }
    return true;
}

// Game calls these after validation and acceptance, with cash and ownership unchanged since validation.
void Economy::tradePropertyForCash(Player &seller, Player &buyer, Ownable &property, int price, const Board &board) {
    buyer.payMoney(price);
    seller.receiveMoney(price);
    property.setOwner(&buyer);
}

void Economy::swapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board) {
    firstProp.setOwner(&second);
    secondProp.setOwner(&first);
}

int Economy::calculateNetWorth(const Player &owner, const Board &board) {
    int total = owner.getCash();

    // Iterate through the entire list of owned properties, add the total purchase cost to it
    for (const Ownable *property : board.getOwnedProperties(owner)) {
        total += property->getPurchaseCost();

        // Dynamic cast into academicbuilding to see if it can have improvements, if it does then add those costs
        const auto *building = dynamic_cast<const AcademicBuilding *>(property);
        if (building != nullptr) {
            total += building->getImprovements() * building->getImprovementCost();
        }
    }

    // NOTE BE CAREFUL, FOR TUITON THEY USE TOTAL NETWORTH, BUT FOR SEEING IF THEY CAN
    // AFFORD TO NOT GO BANKRUPT, U GOTTA ACCOUNT THAT SELLING DOESN'T GIVE FULL VALUE
    // I THINK ITS DIVIDE BY 2??
    return total;
}

Economy::TuitionOffer Economy::quoteTuition(const Player &player, const Board &board) {
    return {FLAT_TUITION, calculateNetWorth(player, board) / TUITION_PERCENT_DIVISOR};
}

bool Economy::canDeclareBankruptcy(const Player &debtor, int amountOwed) {
    return !debtor.getBankrupt() && debtor.getCash() < amountOwed;
}

Economy::BankruptcyResult Economy::settleBankruptcy(Player &debtor, Player *creditor, Board &board) {
    BankruptcyResult result;
    int cash = debtor.getCash();

    // If the creditor is not bank, ie they landed on someones building
    debtor.payMoney(cash);
    if (creditor != nullptr) {
        creditor->receiveMoney(cash);
    }

    // Have debtor use up the cups, if creditor aint bank then have them receieve
    while (debtor.useCup()) {
        if (creditor != nullptr) {
            creditor->receiveCup();
        }
    }

    // Iterate thru the board for properties owned by debtor
    for (int i = 0; i < board.getSize(); ++i) {
        // Skip the squares that can't be owned and properties owned by someone else
        auto *property = dynamic_cast<Ownable *>(&board.getSquare(i));
        if (property == nullptr || property->getOwner() != &debtor) {
            continue;
        }

        // Give property to creditor
        property->setOwner(creditor);

        // If the creditor is bank, then do some lil stuff, if not don't do that stuff
        if (creditor == nullptr) {
            // Reset the property before auction, cuz it returns to open market as unmortgaged
            // Also clear improvements 
            property->setMortgaged(false);
            auto *building = dynamic_cast<AcademicBuilding *>(property);
            if (building != nullptr) {
                while (building->getImprovements() > 0) {
                    building->sellImprovement();
                }
            }
            result.propToAuction.push_back(property);
        } else if (property->isMortgaged()) {
            result.mortPropTransfer.push_back(property);
            result.mortgageFees += mortgageFee(*property);
        }
    }

    // Set player to bankrupt
    debtor.setBankrupt(true);
    return result;
}

Economy::DebtManager::DebtManager(): mortgageTransfers{}, paymentDebtor{nullptr}, paymentCreditor{nullptr}, amountOwed{0}, mortgageFeePaid{false} {}

void Economy::DebtManager::requestPayment(Player &player, int amount, Player *creditor) {
    // try to collect the payment immediately. if it fails, record it for retry
    // only one regular debt can be pending at a time
    if (paymentDebtor == nullptr && !tryPayment(player, amount, creditor)) {
        paymentDebtor = &player;
        paymentCreditor = creditor;
        amountOwed = amount;
    }
}

// resolve mortgage transfers first, then retry the regular debt
// return the player who paid the regular debt, or nullptr if none was paid
Player *Economy::DebtManager::tryPayDebt() {
    while (!mortgageTransfers.empty()) {
        const MortgageTransfer &transfer = mortgageTransfers.front();
        const int result = processMortgageTransfer(
            *transfer.recipient, *transfer.property, mortgageFeePaid);

        if (result == MORTGAGE_TRANSFER_NEEDS_PAYMENT) {
            return nullptr;
        }
        if (result == MORTGAGE_TRANSFER_OFFER_UNMORTGAGE) {
            // the fee is paid, leave the transfer queued until the player chooses
            mortgageFeePaid = true;
            return nullptr;
        }

        // paid flag beliongs to the transferat the front of the queue
        mortgageTransfers.erase(mortgageTransfers.begin());
        mortgageFeePaid = false;
    }

    Player *debtor = paymentDebtor;
    if (debtor == nullptr || !tryPayment(*debtor, amountOwed, paymentCreditor)) {
        return nullptr;
    }

    paymentDebtor = nullptr;
    paymentCreditor = nullptr;
    amountOwed = 0;
    return debtor;
}

// Only the recipient of the first queued transfer can owe a transfer fee
Player *Economy::DebtManager::mortgageFeeDebtor() const {
    if (mortgageTransfers.empty() || mortgageFeePaid) {
        return nullptr;
    }
    return mortgageTransfers.front().recipient;
}

// An unpaid mortgage transfer fee takes priority over the regular debt
Player *Economy::DebtManager::getPaymentDebtor() const {
    if (Player *recipient = mortgageFeeDebtor()) {
        return recipient;
    }
    return paymentDebtor;
}

Player *Economy::DebtManager::getPaymentCreditor() const {
    if (mortgageFeeDebtor() != nullptr) {
        return nullptr; // The mortgage transfer fee is owed to the bank.
    }
    return paymentCreditor;
}

int Economy::DebtManager::getAmountOwed() const {
    if (mortgageFeeDebtor() != nullptr) {
        return mortgageFee(*mortgageTransfers.front().property);
    }
    return amountOwed;
}

void Economy::DebtManager::queueMortgageTransfers(const vector<Ownable *> &properties) {
    for (Ownable *property : properties) {
        mortgageTransfers.push_back(MortgageTransfer{property, property->getOwner()});
    }
}

const Ownable *Economy::DebtManager::getMortgageTransfer() const {
    if (!mortgageFeePaid || mortgageTransfers.empty()) {
        return nullptr;
    }
    return mortgageTransfers.front().property;
}

bool Economy::DebtManager::answerMortgageTransfer(bool unmortgageProperty) {
    if (getMortgageTransfer() == nullptr) {
        return false;
    }

    // Finish the transfer once the recipient keeps or successfully unmortgages it
    const MortgageTransfer &transfer = mortgageTransfers.front();
    if (unmortgageProperty && !unmortgage(*transfer.recipient, *transfer.property, true)) {
        return false;
    }

    mortgageTransfers.erase(mortgageTransfers.begin());
    mortgageFeePaid = false;
    return true;
}

void Economy::DebtManager::clearBankruptPlayer(Player &player) {
    // clear the player's debt if they went bankrupt owing money
    if (paymentDebtor == &player) {
        paymentDebtor = nullptr;
        paymentCreditor = nullptr;
        amountOwed = 0;
    } else if (paymentCreditor == &player) {
        // keep the debt outstanding and direct the payment to the bank
        paymentCreditor = nullptr;
    }

    // reset the fee flag if the first transfer is about to be removed
    if (!mortgageTransfers.empty() && mortgageTransfers.front().recipient == &player) {
        mortgageFeePaid = false;
    }

    // drop transfers to the bankrupt player, erase() returns the next iterator
    vector<MortgageTransfer>::iterator transfer = mortgageTransfers.begin();
    while (transfer != mortgageTransfers.end()) {
        if (transfer->recipient == &player) {
            transfer = mortgageTransfers.erase(transfer);
        } else {
            ++transfer;
        }
    }
}
