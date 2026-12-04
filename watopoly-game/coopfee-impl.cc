module CoopFee;

import <string>;

CoopFee::CoopFee(int position) : Unownable{"Coop Fee", position} {}

void CoopFee::action(GameContext &game, Player &player) {
    const int fee = 150;
    game.addMessage("Co-op Fee: You owe $" + std::to_string(fee) + ".");
    game.requestPayment(player, fee);
}
