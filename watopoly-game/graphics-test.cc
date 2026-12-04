import <iostream>;
import <string>;
import <memory>;
import <exception>;
import <chrono>;

import Game;
import Player;
import Display;
import GraphicsDisplay;

using namespace std;

int main(int argc, char *argv[]) {
    bool graphicsEnabled = false;

    for (int i = 1; i < argc; ++i) {
        string argument = argv[i];

        if (argument == "-graphics") {
            graphicsEnabled = true;
        }
    }

    Game game{2};

    game.addPlayer("Goose", 'G');
    game.addPlayer("Bus", 'B');

    Display display{game};
    game.attach(&display);

    unique_ptr<GraphicsDisplay> graphics = nullptr;

    if (graphicsEnabled) {
        try {
            graphics = make_unique<GraphicsDisplay>(game);
            game.attach(graphics.get());
        } catch (const exception &e) {
            game.addMessage("Graphics unavailable. Continuing in ASCII mode.");
        }
    }

    cout << "\033[2J\033[H";
    display.render();

    if (graphics != nullptr) {
        graphics->render();
    }

    string command;

    while (cin >> command) {
        if (command == "quit") {
            break;
        }

        game.clearMessages();

        if (command == "roll") {
            Player &player = game.getPlayer(0);
            player.setPosition((player.getPosition() + 7) % 40);
            game.addMessage("Goose rolled a 7.");

        } else if (command == "move") {
            Player &player = game.getPlayer(1);
            player.setPosition((player.getPosition() + 3) % 40);
            game.addMessage("Bus moved 3 squares.");

        } else if (command == "refresh") {
            game.addMessage("Board manually refreshed.");

        } else {
            game.addMessage("Unknown command.");
        }

        display.render();

        if (graphics != nullptr) {
            graphics->render();
        }
    }

    if (graphics != nullptr) {
        game.detach(graphics.get());
    }

    game.detach(&display);
}
