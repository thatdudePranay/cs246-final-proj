module Economy;

using namespace std;

bool Economy::tryPayment(Player &payer, int amount, Player *creditor = nullptr) {
    // If you cannot pay, return false, caller will begin bankruptcy procedure
    if (!buyer.payMoney(amount)) {
        return false;
    }

    // Else they can pay, so check who it goes to
    if (creditor == nullptr) {
        return true;
    } else {
        creditor.cash += amount;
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

bool Economy::mortgage(Player &owner, Ownable &property) {
    // Check if it has improvements (first cast into if its a academic building thing)
    const AcademicBuilding *building = dynamic_cast<const AcademicBuilding *>(&property);

    // This property cannot be mortgaged yet cuz it has improvements 
    if (building != nullptr && building->getImprovements() > 0) { return false; }

    // Not owned by right person
    if (property.getOwner() != owner) { return false; }

    // Already mortgage
    if (property.isMortgaged == true) { return false; }

    // Else it works
    property.setMortgaged(true); 
    owner.cash += property.getPurchaseCost() * 0.5;
}

bool Economy::unmortgage(Player &owner, Ownable &property, bool afterAuction = false) {
    // Not owned by you
    if (property.getOwner() != owner) { return false; }

    // Already unmortgage
    if (property.isMortgaged == false) { return false; }

    // Check the cost of unmortgaging and if you cant afford it
    int unmortgageCost = property.getPurchaseCost() * (afterAuction ? 0.5 : 0.6);
    if (!buyer.payMoney(unmortgageCost)) { return false; }

    // Else you can unmortgage
    property.setMortgaged(false);
}

bool Economy::buyImprovement(Player &owner, AcademicBuilding &building, const Board &board) {
    // Can't afford the improvement
    if (!owner.payMoney(building.getImprovementCost())) { return false; }

    // Not owned by you
    if (building.getOwner() != owner) { return false; }

    // Is currently mortgaged
    if (building.isMortgaged() == true) { return false; }

    // Have you already maxed out improvements
    if (building.getImprovements() >= 5) { return false; }

    // Check if you own the monopoly
    // implement later
    // woot woot woot woot, pranay finish up

    // Else you can improve
    building.buildImprovement();
    return true;
}

bool Economy::sellImprovement(Player &owner, AcademicBuilding &building) {
    // Not owned by you
    if (building.getOwner() != owner) { return false; }

    // Is currently mortgaged
    if (building.isMortgaged() == true) { return false; }

    // No improvements to sell
    if (building.getImprovements() <= 0) { return false; }

    // Else you can sell improvement
    building.sellImprovement();
    owner.receiveMoney(0.5 * building.getImprovementCost());
    return true;
}

bool Economy::tradePropertyForCash(Player &seller, Player &buyer, Ownable &property, int price, const Board &board) {}

bool Economy::swapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board);

vector<const Ownable *> Economy::getOwnedProperties(const Player &owner, const Board &board);
int Economy::calculateNetWorth(const Player &owner, const Board &board);

BankruptcyResult Economy::settleBankruptcy(Player &debtor, Player *creditor, Board &board);
