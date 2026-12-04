module Residence;

using namespace std;

Residence::Residence(const string &name, int position) : Ownable {name, position, 200} {};

int Residence::calculateFee(GameContext &game) const {
    // we'd need to get the number of residence's owned by the player to determine rent
    // TO DO ^

    int count = game.countResidencesOwned(*getOwner());

    if (count == 1) return 25;
    if (count == 2) return 50;
    if (count == 3) return 100;
    if (count == 4) return 200;

    return 0;
}
