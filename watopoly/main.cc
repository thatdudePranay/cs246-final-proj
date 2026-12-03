import Game;
import Display;

import <iostream>;

int main(int argc, char* argv[]) {
    //whichever input index we decide is player count, [0] for now
    Game game{argv[0]};
    Display display{game};

    game.attach(&display);
    cout << "\033[2J\033[H";
    display.render();
    // command interpreter stuff here and gameplay
    game.detach(&display);
}
