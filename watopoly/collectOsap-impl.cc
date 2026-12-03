module CollectOsap;

CollectOsap::CollectOsap(int position) : Unownable{"Collect OSAP", position} {};

void CollectOsap::action(GameContext &game, Player &player) {
    game.awardMoney(player, 200);
}
CollectOsap::~CollectOsap() = default;
