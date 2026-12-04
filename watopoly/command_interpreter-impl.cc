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
import Square;

using namespace std;

CommandInterpreter::CommandInterpreter(Game &game, istream&in, bool testing): game{game}, in{in}, testing{testing} {}

bool CommandInterpreter::readReply(string &line) {
    // shows prompt and any message already, then refresh
    game.refreshDisplays();

    // puts the players repsonse into line, returns false if not valid
    if (!getline(in, line)) {
        return false;
    }
    
    // if successful, clear old messages
    game.clearMessages();
    return true;
}

void CommandInterpreter::showTurnPrompt() {
    // if current turn requires a debt thing
    if (const Player *debtor = game.getPaymentDebtor()) {
        const Player *creditor = game.getPaymentCreditor();
        const string recipient = creditor == nullptr ? "the Bank" : creditor->getName();
        game.addMessage(debtor->getName() + " owes $" + to_string(game.getAmountOwed()) + " to " + recipient + " and has $" + to_string(debtor->getCash()) + ".");
        game.addMessage("Enter mortgage, improve <property> sell, trade, bankrupt, or cmd-help.");
        return;
    }

    // commands for normal play
    const Player &player = game.actingPlayer();
    const Square &square = game.getBoard().getSquare(player.getPosition());
    game.addMessage(player.getName() + "'s turn at " + square.getName() + " ($" + to_string(player.getCash()) + ").");
    if (!game.hasRollRemaining()) {
        game.addMessage("Enter next to end your turn, or cmd-help for other commands.");
        return;
    }

    // commands/messages for tims gameplay
    if (player.getInTimsLine()) {
        game.addMessage("Enter roll to try for doubles in the DC Tims Line, or cmd-help for other commands.");
        if (player.getCash() >= Game::TIMS_FEE) {
            game.addMessage("Enter pay to leave Tims for $" + to_string(Game::TIMS_FEE) + ".");
        }
        if (player.getTimsCups() > 0) {
            game.addMessage("Enter cup to use a Roll Up the Rim cup and leave Tims.");
        }
    } else {
        game.addMessage("Enter roll to move, or cmd-help for other commands.");
    }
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
            const Player &buyer = game.actingPlayer();
            const int price = offer->getPurchaseCost();
            const bool canAfford = buyer.getCash() >= price;
            game.addMessage(offer->getName() + " costs $" + to_string(price) + ". " +
                            buyer.getName() + " has $" + to_string(buyer.getCash()) + ".");
            game.addMessage(canAfford
                            ? "Enter buy to purchase it or decline to start an auction."
                            : "You can't afford it. Enter decline to start an auction.");

            if (!readReply(line)) break;

            // Read exactly one word, allowing spaces around it.
            istringstream answer{line};
            string choice, extra;

            if (!(answer >> choice) || (answer >> extra)) {
                choice.clear();
            }
            if (choice == "buy" && canAfford) {
                if (!game.buyOfferedProperty()) {
                    game.addMessage("The purchase could not be completed. Enter decline to start an auction.");
                }
            } else if (choice == "decline") {
                game.declineOfferedProperty();
            } else {
                game.addMessage(canAfford ? "Please enter buy or decline." : "Please enter decline.");
            }

            // Recheck Game on the next iteration
            // A decline creates an auction, while an invalid answer leaves the purchase offer pending
            continue;
        }

        const Economy::TuitionOffer &tuition = game.getTuitionOffer();
        if (tuition.percentage >= 0) {
            game.addMessage(game.currentPlayerName() + ", choose how to pay Tuition.");
            game.addMessage("Enter flat for $" + to_string(tuition.flat) + " or percent for $" +
                            to_string(tuition.percentage) + " (10% of net worth).");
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
            const bool hasCup = game.actingPlayer().getTimsCups() > 0;
            const string payment = "Enter pay for the $" + to_string(Game::TIMS_FEE) + " fee";
            game.addMessage(game.currentPlayerName() + " must leave Tims after three failed rolls.");
            game.addMessage(payment + (hasCup ? " or cup to use a Roll Up the Rim cup." : "."));
            if (!readReply(line)) break;

            istringstream answer{line};
            string choice, extra;
            if ((answer >> choice) && !(answer >> extra) && (choice == "pay" || choice == "cup")) {
                game.leaveTims(choice == "cup");
            } else {
                game.addMessage("Choose how to leave Tims before continuing.");
            }
            continue;
        }

        if (const Player *recipient = game.getTradeRecipient()) {
            const auto &offer = game.getTradeOffer();
            const string cash = "$" + to_string(offer.cash);
            const string give = offer.give == nullptr ? cash : offer.give->getName();
            const string receive = offer.receive == nullptr ? cash : offer.receive->getName();
            game.addMessage(offer.offerer->getName() + " offers " + give + " for " + recipient->getName() + "'s " + receive + ".");
            game.addMessage(recipient->getName() + ", enter accept or reject.");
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
            game.addMessage(property->getOwner()->getName() + " received " + property->getName() + " with a mortgage.");
            game.addMessage("Enter unmortgage to pay the principal now, or keep to leave it mortgaged.");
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

        showTurnPrompt();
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

    const bool hasDebt = game.getPaymentDebtor() != nullptr;
    if (hasDebt && (cmd == "roll" || cmd == "next" || cmd == "pay" || cmd == "cup" || cmd == "unmortgage" || cmd == "save")) {
        game.addMessage("Resolve the outstanding debt before using " + cmd + ".");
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
        string extra;
        if (iss >> extra) {
            game.addMessage("Enter " + cmd + " by itself.");
        } else {
            game.leaveTims(cmd == "cup");
        }
    } else if (cmd == "trade") {
        handleTrade(iss);
    } else if (cmd == "improve") {
        string property, action;
        if (iss >> property >> action && (action == "buy" || action == "sell")) {
            if (hasDebt && action == "buy") {
                game.addMessage("Resolve the outstanding debt before buying improvements.");
            } else {
                game.improve(property, action);
            }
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
            ostringstream details;
            if (saveManager.save(game, filename, details)) {
                game.addMessage("Game successfully saved to " + filename + ".");
            } else {
                istringstream errors{details.str()};
                string message;
                getline(errors, message);
                game.addMessage(message.empty() ? "Failed to save game." : message);
            }
        } else {
            game.addMessage("Save command is: save <filename>");
        }
    } else if (cmd == "cmd-help") {
        game.addMessage("assets shows your holdings. all shows everyone's.");
        if (hasDebt) {
            game.addMessage("Raise money with mortgage <property>, improve <property> sell,");
            game.addMessage("or trade <name> <give> <receive>. Enter bankrupt to drop out.");
        } else {
            if (testing && game.hasRollRemaining()) {
                game.addMessage("In testing mode, roll <die1> <die2> uses the given dice.");
            }
            game.addMessage("trade <name> <give> <receive>, improve <property> buy or sell");
            game.addMessage("mortgage <property>, unmortgage <property>, save <filename>");
        }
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
