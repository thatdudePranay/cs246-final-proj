module Economy;

import <limits>;
import <vector>;
import AcademicBuilding;
import Board;
import Ownable;
import Player;
import Square;

using namespace std;

/*
SYNTAX TO CHECK IF A GIVEN PROPERTY'S MONOPOLY'S PROPERTIES ALL HAVE SAME OWNER
if (!building.getMonopoly()->isOwnedBy(player)) {
    cout << "You must own the entire monopoly!" << endl;
    return;
}*/

bool Economy::tryPayment(Player &payer, int amount, Player *creditor) {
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

bool Economy::buyImprovement(Player &owner, AcademicBuilding &building, const Board &board) {
    // Not owned by you
    if (building.getOwner() != &owner) { return false; }

    // Is currently mortgaged
    if (building.isMortgaged() == true) { return false; }

    // Have you already maxed out improvements
    if (building.getImprovements() >= 5) { return false; }

    // Check if you own the monopoly
    // implement later
    // woot woot woot woot, pranay finish up

    // Can't afford the improvement
    if (!owner.payMoney(building.getImprovementCost())) { return false; }


    // Else you can improve
    building.buildImprovement();
    return true;
}

bool Economy::sellImprovement(Player &owner, AcademicBuilding &building) {
    // Not owned by you
    if (building.getOwner() != &owner) { return false; }

    // Is currently mortgaged
    if (building.isMortgaged() == true) { return false; }

    // No improvements to sell
    if (building.getImprovements() <= 0) { return false; }

    // Else you can sell improvement
    building.sellImprovement();
    owner.receiveMoney(0.5 * building.getImprovementCost());
    return true;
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

    const long long sellerBalance = static_cast<long long>(seller.getCash()) + price;
    return property.getOwner() == &seller &&
           price >= 0 && buyer.getCash() >= price &&
           sellerBalance <= numeric_limits<int>::max() &&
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
const char *Economy::tradeError(const TradeOffer &offer, const Board &board) {
    if (offer.offerer == nullptr || offer.recipient == nullptr ||
        (offer.give == nullptr && offer.receive == nullptr)) {
        return "That trade isn't allowed.";
    }
    if ((offer.give != nullptr && offer.give->isMortgaged()) ||
        (offer.receive != nullptr && offer.receive->isMortgaged())) {
        return "Mortgage transfer fees aren't supported yet.";
    }

    Player &offerer = *offer.offerer;
    Player &recipient = *offer.recipient;
    bool allowed;
    if (offer.give == nullptr) {
        allowed = canTradePropertyForCash(recipient, offerer, *offer.receive, offer.cash, board);
    } else if (offer.receive == nullptr) {
        allowed = canTradePropertyForCash(offerer, recipient, *offer.give, offer.cash, board);
    } else {
        allowed = canSwapProperties(offerer, *offer.give, recipient, *offer.receive, board);
    }
    return allowed ? nullptr : "That trade isn't allowed.";
}

// apply the trade offer
bool Economy::applyTrade(const TradeOffer &offer, const Board &board) {
    // see if theres any errors with the offer
    if (tradeError(offer, board)) {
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

vector<const Ownable *> Economy::getOwnedProperties(const Player &owner, const Board &board) {
    // Properties list
    vector<const Ownable *> properties;

    // Go through the entire board, for each board dynamic cast into ownable
    // If it is an Ownable, then see if the owner is the player, if so add it to list 
    for (int i = 0; i < board.getSize(); ++i) {
        const auto *property = dynamic_cast<const Ownable *>(&board.getSquare(i));
        if (property != nullptr && property->getOwner() == &owner) {
            properties.push_back(property);
        }
    }

    return properties;
}

int Economy::calculateNetWorth(const Player &owner, const Board &board) {
    int total = owner.getCash();

    // Iterate through the entire list of owned properties, add the total purchase cost to it
    for (const Ownable *property : getOwnedProperties(owner, board)) {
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
            // Game uses this list to manage new owner's mortgage fees
            result.mortPropTransfer.push_back(property);
        }
    }

    // Set player to bankrupt
    debtor.setBankrupt(true);
    return result;
}
