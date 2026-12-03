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
import SaveManager;

using namespace std;

CommandInterpreter::CommandInterpreter(Game &game, istream&in, bool testing): game{game}, in{in}, testing{testing} {}

bool CommandInterpreter::readReply(string &line) {
    game.refreshDisplays();
    if (!getline(in, line)) {
        return false;
    }
    game.clearMessages();
    return true;
}

void CommandInterpreter::run() {
    string line;

    while(game.isOver() == false) {
        // Run a pending auction before asking for another command.
        if (Auction *auction = game.getActiveAuction()) {
            auction->bidding(in, game);

            // The auction may have stopped because the input stream ended
            if (!in) break;
            game.finishAuction();
            continue;
        }

        // Game supplies the name and price for the prompt
        // Check if we want to prompt for a purchase offer
        if (auto offer = game.getPurchaseOffer()) {
            game.addMessage("Buy " + offer->getName() + " for $" + to_string(offer->getPurchaseCost()) + "? Enter buy or decline.");

            if (!readReply(line)) break;

            // Read exactly one word, allowing spaces around it.
            istringstream answer{line};
            string choice, extra;

            if (!(answer >> choice) || (answer >> extra)) {
                game.addMessage("Please enter buy or decline.");
            } else if (choice == "buy") {
                if (!game.buyOfferedProperty()) {
                    game.addMessage("Purchase failed. Enter decline to start an auction.");
                }
            } else if (choice == "decline") {
                game.declineOfferedProperty();
            } else {
                game.addMessage("Please enter buy or decline.");
            }

            // Recheck Game on the next iteration
            // A decline creates an auction, while an invalid answer leaves the purchase offer pending
            continue;
        }

        const Economy::TuitionOffer &tuition = game.getTuitionOffer();
        if (tuition.percentage >= 0) {
            game.addMessage("Pay $" + to_string(tuition.flat) + " or 10% of net worth ($" + to_string(tuition.percentage) + ")? Enter flat or percent.");
            if (!readReply(line)) break;

            istringstream answer{line};
            string choice, extra;
            if ((answer >> choice) && !(answer >> extra) &&
                (choice == "flat" || choice == "percent")) {
                game.payTuition(choice == "percent");
            } else {
                game.addMessage("Please enter flat or percent.");
            }
            continue;
        }

        // If they're on third turn in tims, they gottttta leave
        if (game.hasPendingTimsMove()) {
            game.addMessage("Enter pay or cup to leave Tims.");
            if (!readReply(line)) break;

            if (line != "pay" && line != "cup") {
                game.addMessage("Please enter pay or cup.");
            } else if (!game.leaveTims(line == "cup")) {
                game.addMessage("You can't leave Tims with that choice.");
            }
            continue;
        }

        if (const Player *recipient = game.getTradeRecipient()) {
            game.addMessage(recipient->getName() + ", accept or reject the trade.");
            if (!readReply(line)) break;

            istringstream answer{line};
            string choice, extra;
            if ((answer >> choice) && !(answer >> extra) &&
                (choice == "accept" || choice == "reject")) {
                game.answerTrade(choice == "accept");
            } else {
                game.addMessage("Please enter accept or reject.");
            }
            continue;
        }

        if (const Ownable *property = game.getMortgageTransfer()) {
            game.addMessage(property->getOwner()->getName() + ", " + property->getName() + " is mortgaged. Enter unmortgage or keep.");
            if (!readReply(line)) break;

            istringstream answer{line};
            string choice, extra;
            if (!(answer >> choice) || (answer >> extra) ||
                (choice != "unmortgage" && choice != "keep")) {
                game.addMessage("Please enter unmortgage or keep.");
            } else if (!game.answerMortgageTransfer(choice == "unmortgage")) {
                game.addMessage("You can't afford to unmortgage it. You can enter keep.");
            }
            continue;
        }

        if (const Player *debtor = game.getPaymentDebtor()) {
            game.addMessage(debtor->getName() + " owes $" + to_string(game.getAmountOwed()) + ". Mortgage, sell improvements, trade, or declare bankruptcy.");
        } else {
            game.addMessage(game.currentPlayerName() + ", enter a command.");
        }
        if (!readReply(line)) break;
        interpret(line);
    }

    // Input can also end mid-game, so check before announcing a winner
    if (game.isOver() == true) {
        game.addMessage("With all the other players declaring bankruptcy, " + game.winnerName() + " has won Watopoly!");
        game.refreshDisplays();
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
            game.addMessage("Enter roll (or roll <die1> <die2> in testing mode).");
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
            game.addMessage("Enter two nonnegative integers.");
            return;
        }

        // All good, so roll the test one
        game.roll(die1, die2);
    } else if (cmd == "next") {
        game.nextTurn();
    } else if (cmd == "pay" || cmd == "cup") {
        if (!game.leaveTims(cmd == "cup")) {
            game.addMessage("You can't leave Tims with that choice.");
        }
    } else if (cmd == "trade") {
        handleTrade(iss);
    } else if (cmd == "improve") {
        string property, action;
        if (iss >> property >> action && (action == "buy" || action == "sell")) {
            game.improve(property, action);
            // improve must check property's ownership, owner has funds to buy if buy, and which improvements have been made

        } else {
            game.addMessage("Improve commands are: improve <property> buy/sell");
        }
    } else if (cmd == "mortgage") {
        string property;
        if (iss >> property) {
            game.mortgage(property);
            // mortgage must check property's ownership and mortgage status
            // must update property ownership and rent charges/monopolies
        } else {
            game.addMessage("Mortgage command is: mortgage <property>");
        }
    } else if (cmd == "unmortgage") {
        string property;
        if (iss >> property) {
            game.unmortgage(property);
            // unmortgage must check property's ownership and mortgage status
            // must update property ownership and rent charges/monopolies
        } else {
            game.addMessage("Unmortgage command is: unmortgage <property>");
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
            SaveManager saveManager;
            if (saveManager.save(game, filename, cout)) {
                game.addMessage("Game successfully saved to " + filename + ".");
            } else {
                game.addMessage("Failed to save game.");
            }  
            
            game.refreshDisplays();

        } else {
            game.addMessage("Save command is: save <filename>");
        }
    } else if (cmd == "cmd-help") {
        game.addMessage("roll, next, pay, cup, trade <name> <give> <receive>, improve <property> buy/sell");
        game.addMessage("mortgage <property>, unmortgage <property>, bankrupt, assets, all, save <filename>");
    }
    else {
        game.addMessage("Unknown command: " + cmd + ". Enter cmd-help for valid commands.");
    }
}

// just a massive thing to handle trade specifically
void CommandInterpreter::handleTrade(istringstream &args) {
    string name, give, receive, extra;
    if (!(args >> name >> give >> receive) || (args >> extra)) {
        game.addMessage("Trade command is: trade <name> <give> <receive>");
        return;
    }

    // find the properties and see if its valid trade given # of prropersties
    Ownable *given = game.findProperty(give);
    Ownable *wanted = game.findProperty(receive);
    if (given == nullptr && wanted == nullptr) {
        game.addMessage("A trade needs at least one property.");
        return;
    }

    // see how much cash is being offered
    int cash = 0;
    if (given == nullptr || wanted == nullptr) {
        istringstream amount{given == nullptr ? give : receive};
        if (!(amount >> cash) || !amount.eof() || cash < 0) {
            game.addMessage("Enter a property name or a nonnegative cash amount.");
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
        game.addMessage("No player named " + name + ".");
        return;
    }

    // create a trade offer, if any error then tell
    const Economy::TradeOffer offer{&game.actingPlayer(), recipient, given, wanted, cash};
    game.trade(offer);
}

void CommandInterpreter::printAssets(const Player &player) {
    // go thru and print thru the assets
    game.addMessage(player.getName() + " has $" + to_string(player.getCash()) + ".");

    for (const Ownable *property : game.getBoard().getOwnedProperties(player)) {
        game.addMessage("  " + property->getName());
    }
}
