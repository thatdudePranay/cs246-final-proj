import <iostream>;
import <string>;
import <memory>;
import <exception>;

import Game;
import Display;
import GraphicsDisplay;

using namespace std;

int main(int argc, char* argv[]) {
    bool graphicsEnabled = false;
    
    for (int i = 1; i < argc; ++i) {
        string argument = argv[i];

        if (argument == "-graphics") {
            graphicsEnabled = true;
        }
    }
    //whichever input index we decide is player count, [0] for now
    Game game{2}; //temp player intialization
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
    // command interpreter stuff here and gameplay
    if (graphics != nullptr) {
        graphics->render();
    }

    // Command interpreter initialization goes here.

    // Gameplay loop goes here.

    //Detach observers before destruction
    if (graphics != nullptr) {
        game.detach(graphics.get());
    }

    game.detach(&display);
}
