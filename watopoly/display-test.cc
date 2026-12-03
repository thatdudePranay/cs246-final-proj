import <iostream>;
import Game;
import Display;
import Board;
import Player;
import Square;

using namespace std;

int main() {
    Game game{2};

    // Manually create test players
    game.addPlayer("Goose", 'G');
    game.addPlayer("Bus", 'B');

    Display display{game};
    game.attach(&display);

    // Simulate player positions
    game.getPlayer(0).setPosition(1);
    game.getPlayer(1).setPosition(12);

    // Simulate improvements on AL
    game.getBoard().getSquare(1).buildImprovement();
    game.getBoard().getSquare(1).buildImprovement();
    game.getBoard().getSquare(1).buildImprovement();

    // Simulate a mortgaged ML
    game.getBoard().getSquare(3).setMortgaged(true);

    game.addMessage("Welcome to Watopoly!");
    game.addMessage("Testing ASCII Display.");
    game.addMessage("AL has three improvements.");
    game.addMessage("ML is mortgaged.");

    cout << "\033[2J\033[H";

    display.render();

    cin.get();

    // Simulate another game state
    game.clearMessages();

    game.getPlayer(0).setPosition(20);
    game.getPlayer(1).setPosition(20);

    game.addMessage("Both players moved to Goose Nesting.");

    display.render();

    cin.get();

    game.detach(&display);
}
