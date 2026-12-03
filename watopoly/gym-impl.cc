module Gym;

using namespace std;

Gym::Gym(const string &name, int position) : Ownable{name, position, 150} {};

int Gym::calculateFee(GameContext &game) const {
    // could eventually have Game enter a pending gym-roll state 
    // and have CommandInterpreter wait for the user to enter roll before resolving the fee.
    int count = game.countGymsOwned(*getOwner());
    int diceSum = game.rollDie() + game.rollDie();
    if (count == 1) {
        return 4 * diceSum;
    } else if (count == 2) {
        return 10 * diceSum;
    }
    return 0;
}
