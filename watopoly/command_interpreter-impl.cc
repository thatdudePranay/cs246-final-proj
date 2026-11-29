module CommandInterpreter;

import <iostream>;
import <sstream>;
import <string>;
import GameError;

using namespace std;

CommandInterpreter::CommandInterpreter(Game &game, istream&in, ostream &out, bool testing) : 
                                        game{game}, in{in}, out{out}, testing{testing} {}

void CommandInterpreter::run() {
    string line;

    while(game.isOver() == false) {
        out << game.currentPlayerName() << ">> ";

        if (!getline(in, line)) {
            break;
        }

        try {
            interpret(line);
        } catch (GameError &e) { // if command cannot be interpreted, throw an error using GameError object
            out << e.what() << endl;
        }
    }

    if (game.isOver() == true) {
        out << "With all the other players declaring bankruptcy, " << game.winnerName() << " has won Watopoly!" << endl; 
        // need function in Game that provides name of Winner (winerName for now)
    }
}

void CommandInterpreter::interpret(const string &line) {
    istringstream iss{line};
    string cmd;

    if (!(iss >> cmd)) { // if line is blank or only whitespace
        return;
    }

    if (cmd == "roll") {
        int die1, die2;

        if(testing && (iss >> die1 >> die2)) { // if roll(die1, die2) (only for testing)
            if (die1 < 0 || die2 < 0) {
                out << "Roll (testing) command should be called as follows: roll <die1> <die2>" << endl;
            } else {
                game.roll(die1, die2);
            }
        } else { // if roll()
            game.roll();
        }
    } else if (cmd == "next") {
        game.nextTurn();
    } else if (cmd == "trade") {
        string name, give, receive;
        if (iss >> name >> give >> receive) {
            game.trade(name, give, receive); 
            // trade must check if valid receiver, giver has funds/property to give, receiver has funds/property to give
            // trade must also check if any mentioned property is part of monopoly, it does not have improvements
            // trade must also check that both things given and received are not money
            // update property ownership accordingly (and possibly monopolies)
        } else {
            out << "Trade command should be called as follows: trade <name> <give> <receive>" << endl;
        }
    } else if (cmd == "improve") {
        string property, action;
        if (iss >> property >> action && (action == "buy" || action == "sell")) {
            game.improve(property, action);
            // improve must check property's ownership, owner has funds to buy if buy, and which improvements have been made

        } else {
            out << "Improve command should be called as follows: improve <property> buy/sell" << endl;
        }
    } else if (cmd == "mortgage") {
        string property;
        if (iss >> property) {
            game.mortgage(property);
            // mortgage must check property's ownership and mortgage status
            // must update property ownership and rent charges/monopolies
        } else {
            out << "Mortgage command should be called as follows: mortgage <property>" << endl;
        }
    } else if (cmd == "unmortgage") {
        string property;
        if (iss >> property) {
            game.unmortgage(property);
            // unmortgage must check property's ownership and mortgage status
            // must update property ownership and rent charges/monopolies
        } else {
            out << "Unmortgage command should be called as follows: unmortgage <property>" << endl;
        }
    } else if (cmd == "bankrupt") {
        game.bankrupt();
        // must check if the player has less money than they must give

    } else if (cmd == "assets") {
        game.assets();

    } else if (cmd == "all") {
        game.all();

    } else if (cmd == "save") {
        string filename;
        if (iss >> filename) {
            game.save(filename);
            out << "Game saved to file: " << filename << "." << endl;
        } else {
            out << "Save command should be called as follows: save <filename>" << endl;
        }

    } else {
        out << "Unknown command: " << cmd << endl;
        out << "Available commands:" << endl;
        out << "roll, next, trade <name> <give> <receive>, improve <property> buy/sell, "
            << "mortgage <property>, unmortgage <property>, bankrupt, assets, all, save <filename>" << endl;
    }
}