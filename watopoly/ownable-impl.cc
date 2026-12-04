module Ownable;
import Player;
import <string>;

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

    // get da ownnnner
    Player *owner = getOwner();

    // if a ownder empty, lets start a purchase offfffer
    if (owner == nullptr) {
        game.offerPurchase(getPosition());
    } else if (owner != &player && !isMortgaged()) {
        // else we make em pay up
        const int fee = calculateFee(game);
        game.addMessage(getName() + " rent: You owe $" + std::to_string(fee) + " to " + owner->getName() + ".");
        game.requestPayment(player, fee, owner);
    }
}

bool Ownable::isOwnable() const { return true; }
