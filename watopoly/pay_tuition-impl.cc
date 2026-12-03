module PayTuition;

import GameContext;
import Player;

Tuition::Tuition(int position) : Unownable{"Tuition", position} {}

// void Tuition::action(GameContext &game, Player &player) {
//     int pay = 0;
//     if (/*we put logic to get the result of asking user for choice here*/) {
//         // if they chose pay 300
//         pay = 300;
//     } else {
//         pay = 0.1 * /*get networth value somehow*/
//     }
//     game.requestPayment(player, pay);
// }

void Tuition::action(GameContext &game, Player &player) {
    game.offerTuitionChoice(player);
    // TODO: Implement tuition choice and payment logic.
    game.addMessage("Landed on Tuition.");
}
