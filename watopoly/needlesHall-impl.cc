module NeedlesHall;

import GameContext;
import Player;
import RandomEvent;

using namespace std;

const int ODDS_LOWER_BOUND = 1;
const int ODDS_UPPER_BOUND = 36;
const int MINUS_TWO_HUNDRED = 2;
const int MINUS_ONE_HUNDRED = 6;
const int MINUS_FIFTY = 12;
const int PLUS_TWENTY_FIVE = 24;
const int PLUS_FIFTY = 30;
const int PLUS_ONE_HUNDRED = 34;
const int PLUS_TWO_HUNDRED = 36;


NeedlesHall::NeedlesHall(int position) : RandomEvent{"Needles Hall", position} {};
void NeedlesHall::executeEvent(GameContext &game, Player &player) {
    int outcome = game.randomInt(ODDS_LOWER_BOUND, ODDS_UPPER_BOUND);

    if (outcome <= MINUS_TWO_HUNDRED) {
        game.addMessage("Needles Hall: You owe $200.");
        // once again like such for all messages
        game.awardMoney(player, -200);
    } else if (outcome <= MINUS_ONE_HUNDRED) {
        game.addMessage("Needles Hall: You owe $100.");
        game.awardMoney(player, -100);
    } else if (outcome <= MINUS_FIFTY) {
        game.addMessage("Needles Hall: You owe $50.");
        game.awardMoney(player, -50);
    } else if (outcome <= PLUS_TWENTY_FIVE) {
        game.addMessage("Needles Hall: You receive $25.");
        game.awardMoney(player, 25);
    } else if (outcome <= PLUS_FIFTY) {
        game.addMessage("Needles Hall: You receive $50.");
        game.awardMoney(player, 50);
    } else if (outcome <= PLUS_ONE_HUNDRED) {
        game.addMessage("Needles Hall: You receive $100.");
        game.awardMoney(player, 100);
    } else {
        game.awardMoney(player, 200);
        game.addMessage("Needles Hall: You receive $200.");
    }
}
