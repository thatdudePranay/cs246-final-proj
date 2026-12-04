import <iostream>;
import <string>;
import <memory>;
import <exception>;
import <sstream>;

import CommandInterpreter;
import Game;
import Display;
import GraphicsDisplay;
import Player;
import SaveManager;

using namespace std;

int main(int argc, char* argv[]) {
    bool graphicsEnabled = false;
    bool testingEnabled = false;
    bool loadEnabled = false;
    string filename;
    
    for (int i = 1; i < argc; ++i) {
        string argument = argv[i];

        if (argument == "-graphics") {
            graphicsEnabled = true;
        } else if (argument == "-testing") {
            testingEnabled = true;
        } else if (argument == "-load") {
            if (i + 1 >= argc || string(argv[i + 1]).starts_with("-")) {
                cerr << "Error: -load requires a filename." << endl;
                return 1;
            }

            loadEnabled = true;
            filename = argv[++i];
        } else {
            cerr << "Unknown argument: " << argument << endl;
            return 1;
        }
    }

    Game game{0}; //temp player intialization
    SaveManager saveManager;

    if (loadEnabled) {
        if (!saveManager.load(game, filename, cout)) {
            return 1;
        }
        game.addMessage("Game successfully loaded from " + filename + ".");
    } else {
        int numPlayers;
        string line;

        while (true) {
            cout << "Enter the number of players (2-6): ";

            if (!getline(cin, line)) {
                return 1;
            }

            istringstream input{line};
            string extra;

            if (input >> numPlayers && numPlayers >= 2 && numPlayers <= 6 && !(input >> extra)) {
                break;
            }
            cout << "Invalid number of players." << endl;
        }
        const string validPieces = "GBDPS$LT";
        string pieceList;
        for (char piece : validPieces) {
            if (!pieceList.empty()) {
                pieceList += ", ";
            }
            pieceList += piece;
        }
        cout << "Valid pieces are: " << pieceList << '\n';

        // now intalizing players
        for (int i = 0; i < numPlayers; ++i) {
            string name;
            char piece;

            while (true) {
                cout << "Enter player " << i + 1 << "'s name and piece: ";

                if (!getline(cin, line)) {
                    return 1;
                }

                istringstream input{line};
                string extra;
                
                if (!(input >> name >> piece) || input >> extra) {
                    cout << "Enter a name followed by a single character." << endl;
                    continue;
                }

                if (name == "BANK") {
                    cout << "BANK is a reserved name." << endl;
                    continue;
                }

                if (validPieces.find(piece) == string::npos) {
                    cout << "Invalid piece. Available piece types: " << pieceList << endl;
                    continue;
                }

                bool duplicate = false;
                for (int j = 0; j < game.getNumPlayers(); ++j) {
                    const Player &existing = game.getPlayer(j);

                    if (existing.getName() == name || existing.getPiece() == piece) {
                        duplicate = true;
                        break;
                    }
                }

                if (duplicate) {
                    cout << "That player name or piece is already taken." << endl;
                    continue;
                }

                break;
            }
            game.addPlayer(name, piece);
        }
        game.addMessage("Welcome to Watopoly!");
    }

    Display display{game};

    unique_ptr<GraphicsDisplay> graphics = nullptr;
    if (graphicsEnabled) {
        try {
            graphics = make_unique<GraphicsDisplay>(game);
        } catch (const exception &e) {
            game.addMessage("Graphics unavailable. Continuing in ASCII mode.");
        }

        if (graphics != nullptr) {
            game.attach(graphics.get());
        }
    }
    if (!graphics) {
        game.attach(&display);
    }

    CommandInterpreter commands{game, cin, testingEnabled};
    commands.run();    
    if (game.isOver()) {
        std::cout << '\n' << game.winnerName() << " is the winner of Watopoly! Congrats!\n";
    }

    //Detach observers before destruction
    if (graphics) {
        game.detach(graphics.get());
    } else {
        game.detach(&display);
    }

    return 0;
}
