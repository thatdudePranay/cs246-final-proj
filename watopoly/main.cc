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


// import <iostream>;
// import CommandInterpreter;
// import Display;
// import Game;

// int main() {
//     Game game{2};
//     game.addPlayer("Goose", 'G');
//     game.addPlayer("Bus", 'B');

//     Display display{game};
//     game.attach(&display);
//     display.render();

//     CommandInterpreter commands{game, std::cin, std::cout, true};
//     commands.run();

//     game.detach(&display);
// }
