module Auction;

import GameError;
import <sstream>;
import <string>;

using namespace std;

void Auction::nextBidder() {
    int numBidders = bidders.size();
    
    turn++;
    turn %= numBidders; // if turn is equal the number of bidders

    // do not ask highest bidder to bid - this case should never run (since auction should alr be over) but it's there in case
    if (bidders[turn] == highestBidder && numBidders > 1) {
        turn++;
        turn %= numBidders;
    }
}

Auction::Auction(Ownable &property, const vector<Player *> &bidders) : property{property}, bidders{bidders}, 
                                                                    highestBidder{nullptr}, highestBid{0}, turn{0} {}

Player *Auction::getBidder() const {
    return bidders[turn];
}

Player *Auction::getWinner() const {
    if (bidders.size() == 1 && bidders[0] == highestBidder) { // if one left and last one standing is a bidder
        return highestBidder;
    }
    return nullptr; // if nobody bid
}

int Auction::getWinningBid() const {
    return highestBid;
}

bool Auction::isOver() const {
    if(bidders.size() == 0 ) { // if nobody bid
        return true;
    } else if(bidders.size() == 1 && bidders[0] == highestBidder) { // if one left and last one standing is a bidder
        return true;
    }
    return false;
}

void Auction::placeBid (Player &player, int amount) {
    if (&player != getBidder()) {
        throw GameError{"Please bid at your turn, " + player.getName() + "."};
    }
    if (amount <= highestBid) {
        throw GameError{"Please bid an amount higher than $" + to_string(highestBid) + "."};
    }
    if (amount > player.getCash()) {
        throw GameError{"Please bid an amount of money that you have ($" + to_string(player.getCash()) + ")."};
    }
    highestBid = amount;
    highestBidder = &player;
    nextBidder();
}

void Auction::withdraw(Player &player) {
    if(&player != getBidder()) {
        throw GameError{"Please wait your turn, " + player.getName() + "."};
    }
    if (&player == highestBidder) {
        throw GameError{"You may not withdraw as your bid is the highest, " + player.getName() + "."};
    }

    bidders.erase(bidders.begin() + turn); // erase only takes an iterator value so we can't just use turn
    
    // since bidder's been erased, turn does not need to be changed unless turn is at last bidder 
    // since no bidder supercedes, the count must reset to 0 as if it were a circle
    if (turn == bidders.size()) { turn = 0; }
    

    // the following code is kinda useless but is there just in case isOver doesn't work

    // if last person left also withdraws, just return and don't bother moving to next person:
    if (bidders.size() == 0) { return; }

    // if bidder is highest bidder --> should be a useless check anyway since isOver will return true
    if(bidders[turn] == highestBidder && bidders.size() > 1) {
        turn++;
        turn %= bidders.size();
    }

}

void Auction::bidding(istream &in, ostream &out) {

    out << property.getName() << " has been put up for auction." << endl;

    while (!isOver()) {
        Player &bidder = *getBidder();

        out << "Current highest bid: $" << highestBid;
        if (highestBidder != nullptr) {
            out << " by " << highestBidder->getName();
        }
        out << "." << endl << bidder.getName() << ", enter a higher bid or withdraw: ";

        string line;
        if (!getline(in, line)) {
            throw GameError{"No input provided during auction."}; // this must be addressed in the catch block of whatever file calls auction
        }
        istringstream iss{line};
        string word;
        iss >> word;

        try {
            if (word == "withdraw") {
                withdraw(bidder);
                out << bidder.getName() << " has withdrawn." << endl;
            } else {
                istringstream num{word};
                int amt;
                if (num >> amt) {
                    placeBid(bidder, amt);
                } else {
                    out << "Enter a number to bid or withdraw." << endl;
                }
            }
        } catch (GameError &e) { // if issues with withdraw or placeBid
            out << e.what() << endl;
        }

    }

    // once bidding is over:

    Player *winner = getWinner();
    if(!winner) { // if nobody bid
        out << "Since everyone withdrew, " << property.getName() << " will stay with the bank." << endl;
        return;
    }

    winner->payMoney(highestBid);
    property.setOwner(winner);
    out << "With a $" << highestBid << " bid, " << winner->getName() << " wins the auction for " << property.getName() << "." << endl;
}