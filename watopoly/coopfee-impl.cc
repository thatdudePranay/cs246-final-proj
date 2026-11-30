module CoopFee;

CoopFee::CoopFee(int position) : Unownable{"Coop Fee", position} {}

void CoopFee::action(GameContext &game, Player &player) {
    game.requestPayment(player, 150);
}
