module Auction;

import GameContext;
import Economy;
import Ownable;
import Player;
import <iostream>;
import <sstream>;
import <string>;
import <vector>;
import <memory>;

using namespace std;

void AuctionQueue::addPlayer(Player &player) {
    players.push_back(&player);
}

void AuctionQueue::enqueue(const vector<Ownable *> &properties) {
    pending.insert(pending.end(), properties.begin(), properties.end());
}

bool AuctionQueue::hasPending() const {
    return active || !pending.empty();
}

Auction *AuctionQueue::getActive() {
    if (!active && !pending.empty()) {
        // build a list of players who can build in auction
        vector<Player *> bidders;
        for (Player *player : players) {
            if (!player->getBankrupt()) {
                bidders.push_back(player);
            }
        }
        // take the next property off the waiting list and make it the active auction
        active = make_unique<Auction>(*pending.front(), bidders);
        pending.erase(pending.begin());
    }
    return active.get();
}

void AuctionQueue::finish() {
    active.reset();
}

void Auction::nextBidder() {
    auto numBidders = bidders.size();
    // Advance to the next bidder, wrapping back to index 0 after the last bidder.
    turn = (turn + 1) % numBidders;

    // The current leader already has a bid in. Give another bidder a chance to respond.
    if (numBidders > 1 && bidders[turn] == highestBidder) {
        turn = (turn + 1) % numBidders;
    }
}

Auction::Auction(Ownable &property, const vector<Player *> &bidders) : property{property}, bidders{bidders}, 
                                                                    highestBidder{nullptr}, highestBid{0}, turn{0} {}

Player *Auction::getBidder() const {
    return isOver() ? nullptr : bidders[turn];
}

Player *Auction::getWinner() const {
    // The last bidder wins only if they placed a bid
    // If nobody has bid, the last bidder can still withdraw
    if (bidders.size() == 1 && bidders[0] == highestBidder) { // if one left and last one standing is a bidder
        return highestBidder;
    }
    return nullptr; // if nobody bid
}

int Auction::getWinningBid() const {
    return highestBid;
}

bool Auction::isOver() const {
    return bidders.empty() || getWinner() != nullptr;
}

bool Auction::placeBid(Player &player, int amount) {
    // Check the turn, bid amount, and available cash before advancing
    // An invalid bid leaves the same bidder at the prompt
    if (getBidder() != &player || amount <= highestBid || amount > player.getCash()) {
        return false;
    }

    highestBid = amount;
    highestBidder = &player;
    nextBidder();
    return true;
}

bool Auction::withdraw(Player &player) {
    if (getBidder() != &player) {
        return false;
    }

    bidders.erase(bidders.begin() + turn);
    // Erasing shifts the next bidder into this index. If we erased the last entry, wrap back to the start
    if (turn == bidders.size()) {
        turn = 0;
    }
    if (!isOver() && bidders[turn] == highestBidder) {
        nextBidder();
    }
    return true;
}
void Auction::bidding(istream &in, GameContext &game) {
    while (!isOver()) {
        Player &bidder = *getBidder();

        game.addMessage(property.getName() + " has been put up for auction.");
        string bidMessage = "Current highest bid: $" + to_string(highestBid);
        if (highestBidder != nullptr) {
            bidMessage += " by " + highestBidder->getName();
        }
        game.addMessage(bidMessage + ".");
        game.addMessage(bidder.getName() + ", it's your turn. Enter a bid amount or type withdraw. You have $" + to_string(bidder.getCash()) + ".");
        game.refreshDisplays();

        string line;

        // If input ends mid-auction, stop before charging anyone
        if (!getline(in, line)) {
            game.addMessage("No more input, so " + property.getName() + " will stay with the bank.");
            game.refreshDisplays();
            return;
        }
        game.clearMessages();

        istringstream iss{line};
        string word;
        string extra;

        // Accept exactly one input, which is a bid amount or "withdraw"
        if (!(iss >> word) || (iss >> extra)) {
            game.addMessage("Enter a number to bid or withdraw.");
            continue;
        }

        if (word == "withdraw") {
            if (withdraw(bidder)) {
                game.addMessage(bidder.getName() + " has withdrawn.");
            }
        } else {
            istringstream num{word};
            int amt;
            char trailing;

            if (!(num >> amt) || (num >> trailing)) {
                game.addMessage("Enter a number to bid or withdraw.");
            } else if (!placeBid(bidder, amt)) {
                if (amt <= highestBid) {
                    game.addMessage("Please bid an amount higher than $" + to_string(highestBid) + ".");
                } else {
                    game.addMessage("Please bid an amount of money that you have ($" + to_string(bidder.getCash()) + ").");
                }
            }
        }
    }

    // once bidding is over:

    Player *winner = getWinner();
    if(!winner) { // if nobody bid
        game.addMessage("Since everyone withdrew, " + property.getName() + " will stay with the bank.");
        return;
    }

    // Use the winning bid as the sale price. Use Economy to transfer ownership only if the winner can pay
    if (!Economy::buyProperty(*winner, property, highestBid)) {
        game.addMessage("The sale of " + property.getName() + " could not be completed.");
        return;
    }
    game.addMessage(winner->getName() + " wins " + property.getName() + " for $" + to_string(highestBid) + ".");
}
