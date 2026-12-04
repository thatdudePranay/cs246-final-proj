module GoToTims;

GoToTims::GoToTims(int position) : Unownable{"Go To Tims", position} {}
void GoToTims::action(GameContext &game, Player &player) {
    game.sendToTims(player);
}
