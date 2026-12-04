module GooseNesting;

GooseNesting::GooseNesting(int position) : Unownable{"Goose Nesting", position} {}

void GooseNesting::action(GameContext &game, Player &player) {
    game.addMessage("You were attacked by nesting geese!");
}
