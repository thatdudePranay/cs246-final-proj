module Ownable;

using namespace std;

Ownable::Ownable(const string &name, int position, int purchaseCost) 
    : Square{name, position}, owner{nullptr}, purchaseCost{purchaseCost}, mortgaged{false} {}

Player *Ownable::getOwner() const {
    return owner;
}

void Ownable::setOwner(Player *owner) {
    this->owner = owner;
}

int Ownable::getPurchaseCost() const {
    return purchaseCost;
}

bool Ownable::isMortgaged() const {
    return mortgaged;
}

void Ownable::setMortgaged(bool status) {
    mortgaged = status;
}

void Ownable::action(GameContext &game, Player &player) {
    //here tell game to execute actions like:
    // if unowned offer to purchase or auction
    // if owned by the player who lands do nun
    // if mortaged do nun
    // otherwise we'd calculate the tutition cost the player who landed owes
    // and request payment

    // Check if owner is empty
    if (getOwner() == nullptr) {
        game.offerPurchase(getPosition());
    }
}

bool Ownable::isOwnable() const { return true; }