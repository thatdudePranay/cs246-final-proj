module CommandInterpreter;

import <iostream>;
import <sstream>;
import <string>;
import Auction;
import Board;
import Economy;
import Game;
import Ownable;
import Player;

using namespace std;

CommandInterpreter::CommandInterpreter(Game &game, istream&in, ostream &out, bool testing) : 
                                        game{game}, in{in}, out{out}, testing{testing} {}

void CommandInterpreter::run() {
    string line;

    while(game.isOver() == false) {
        // Run a pending auction before asking for another command.
        if (Auction *auction = game.getActiveAuction()) {
            auction->bidding(in, out);

            // The auction may have stopped because the input stream ended
            if (!in) break;
            game.finishAuction();
            continue;
        }

        // Game supplies the name and price for the prompt
        // Check if we want to prompt for a purchase offer
        if (auto offer = game.getPurchaseOffer()) {
            out << "Buy " << offer->getName() << " for $"
                << offer->getPurchaseCost() << "? Enter buy or decline: ";

            if (!getline(in, line)) break;

            // Read exactly one word, allowing spaces around it.
            istringstream answer{line};
            string choice, extra;

            if (!(answer >> choice) || (answer >> extra)) {
                out << "Please enter buy or decline.\n";
            } else if (choice == "buy") {
                if (!game.buyOfferedProperty()) {
                    out << "Purchase failed. Enter decline to start an auction.\n";
                }
            } else if (choice == "decline") {
                game.declineOfferedProperty();
            } else {
                out << "Please enter buy or decline.\n";
            }

            // Recheck Game on the next iteration
            // A decline creates an auction, while an invalid answer leaves the purchase offer pending
            continue;
        }

        const Economy::TuitionOffer &tuition = game.getTuitionOffer();
        if (tuition.percentage >= 0) {
            out << "Pay $" << tuition.flat << " or 10% of net worth ($"
                << tuition.percentage << ")? Enter flat or percent: ";
            if (!getline(in, line)) break;

            istringstream answer{line};
            string choice, extra;
            if ((answer >> choice) && !(answer >> extra) &&
                (choice == "flat" || choice == "percent")) {
                game.payTuition(choice == "percent");
            } else {
                out << "Please enter flat or percent.\n";
            }
            continue;
        }

        // If they're on third turn in tims, they gottttta leave
        if (game.hasPendingTimsMove()) {
            out << "Enter pay or cup to leave Tims: ";
            if (!getline(in, line)) break;

            if (line != "pay" && line != "cup") {
                out << "Please enter pay or cup.\n";
            } else if (!game.leaveTims(line == "cup")) {
                out << "You can't leave Tims with that choice.\n";
            }
            continue;
        }

        if (const Player *recipient = game.getTradeRecipient()) {
            out << recipient->getName() << ", accept or reject the trade: ";
            if (!getline(in, line)) break;

            istringstream answer{line};
            string choice, extra;
            if ((answer >> choice) && !(answer >> extra) &&
                (choice == "accept" || choice == "reject")) {
                game.answerTrade(choice == "accept");
            } else {
                out << "Please enter accept or reject.\n";
            }
            continue;
        }

        if (const Ownable *property = game.getMortgageTransfer()) {
            out << property->getOwner()->getName() << ", " << property->getName()
                << " is mortgaged. Enter unmortgage or keep: ";
            if (!getline(in, line)) break;

            istringstream answer{line};
            string choice, extra;
            if (!(answer >> choice) || (answer >> extra) ||
                (choice != "unmortgage" && choice != "keep")) {
                out << "Please enter unmortgage or keep.\n";
            } else if (!game.answerMortgageTransfer(choice == "unmortgage")) {
                out << "You can't afford to unmortgage it. You can enter keep.\n";
            }
            continue;
        }

        if (const Player *debtor = game.getPaymentDebtor()) {
            out << debtor->getName() << " owes $" << game.getAmountOwed()
                << ". Mortgage, sell improvements, trade, or declare bankruptcy.\n"
                << debtor->getName() << ">> ";
        } else {
            out << game.currentPlayerName() << ">> ";
        }
        if (!getline(in, line)) break;
        interpret(line);
    }

    // Input can also end mid-game, so check before announcing a winner
    if (game.isOver() == true) {
        out << "With all the other players declaring bankruptcy, " << game.winnerName() << " has won Watopoly!" << endl; 
    }
}

void CommandInterpreter::interpret(const string &line) {
    istringstream iss{line};
    string cmd;

    if (!(iss >> cmd)) { // if line is blank or only whitespace
        return;
    }

    if (cmd == "roll") {
        string first, second, third;
        
        // A plain "roll" works in either mode
        if (!(iss >> first)) {
            game.roll();
            return;
        }

        // Custom dice require testing mode, and also 2 args exactly
        if (!testing || !(iss >> second) || (iss >> third)) {
            out << "Enter roll (or roll <die1> <die2> in testing mode).\n";
            return;
        }

        // Read each argument as a whole integer so stuff like "2abc" is rejected
        istringstream firstDie{first};
        istringstream secondDie{second};
        int die1, die2;

        // Check if its valid
        if (!(firstDie >> die1) || !firstDie.eof() || 
            !(secondDie >> die2) || !secondDie.eof() || 
            die1 < 0 || die2 < 0) {
            out << "Enter two nonnegative integers.\n";
            return;
        }

        // All good, so roll the test one
        game.roll(die1, die2);
    } else if (cmd == "next") {
        game.nextTurn();
    } else if (cmd == "pay" || cmd == "cup") {
        if (!game.leaveTims(cmd == "cup")) {
            out << "You can't leave Tims with that choice.\n";
        }
    } else if (cmd == "trade") {
        handleTrade(iss);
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
        printAssets(game.actingPlayer());
    } else if (cmd == "all") {
        for (const auto &player : game.getPlayers()) {
            printAssets(*player);
        }
    } else if (cmd == "save") {
        string filename;
        if (iss >> filename) {
            game.save(filename);
            
        } else {
            out << "Save command should be called as follows: save <filename>" << endl;
        }

    } else {
        out << "Unknown command: " << cmd << endl;
        out << "Available commands:" << endl;
        out << "roll, next, pay, cup, trade <name> <give> <receive>, improve <property> buy/sell, "
            << "mortgage <property>, unmortgage <property>, bankrupt, assets, all, save <filename>" << endl;
    }
}

// just a massive thing to handle trade specifically
void CommandInterpreter::handleTrade(istringstream &args) {
    string name, give, receive, extra;
    if (!(args >> name >> give >> receive) || (args >> extra)) {
        out << "Trade command should be called as follows: trade <name> <give> <receive>\n";
        return;
    }

    // find the properties and see if its valid trade given # of prropersties
    Ownable *given = game.findProperty(give);
    Ownable *wanted = game.findProperty(receive);
    if (given == nullptr && wanted == nullptr) {
        out << "A trade needs at least one property.\n";
        return;
    }

    // see how much cash is being offered
    int cash = 0;
    if (given == nullptr || wanted == nullptr) {
        istringstream amount{given == nullptr ? give : receive};
        if (!(amount >> cash) || !amount.eof() || cash < 0) {
            out << "Enter a property name or a nonnegative cash amount.\n";
            return;
        }
    }

    // loop thru the players and find the recipient
    Player *recipient = nullptr;
    for (const auto &player : game.getPlayers()) {
        if (player->getName() == name) {
            recipient = player.get();
            break;
        }
    }
    if (recipient == nullptr) {
        out << "No player named " << name << ".\n";
        return;
    }

    // create a trade offer, if any error then tell
    const Economy::TradeOffer offer{&game.actingPlayer(), recipient, given, wanted, cash};
    game.trade(offer);
}

void CommandInterpreter::printAssets(const Player &player) {
    // go thru and print thru the assets
    out << player.getName() << " has $" << player.getCash() << ".\n";

    for (const Ownable *property : game.getBoard().getOwnedProperties(player)) {
        out << "  " << property->getName() << '\n';
    }
}
