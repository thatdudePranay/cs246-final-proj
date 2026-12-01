module Auction;

// import GameError;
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
    
    highestBid = amount;
    highestBidder = &player;
    nextBidder();
}

void Auction::withdraw(Player &player) {

    bidders.erase(bidders.begin() + turn); // erase only takes an iterator value so we can't just use turn
    
    // since bidder's been erased, turn does not need to be changed unless turn is at last bidder 
    // since no bidder supercedes, the count must reset to 0 as if it were a circle
    if (turn == bidders.size()) { turn = 0; }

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
            out << endl << "No more input, so " << property.getName() << " will stay with the bank." << endl;
            return;
        }
        istringstream iss{line};
        string word;
        iss >> word;

        if (word == "withdraw") {
            withdraw(bidder);
            out << bidder.getName() << " has withdrawn." << endl;
        } else {
            istringstream num{word};
            int amt;

            if (!(num >> amt)) {
                out << "Enter a number to bid or withdraw." << endl;
            } else if (amt <= highestBid) {
                out << "Please bid an amount higher than $" << highestBid << "." << endl;
            } else if (amt > bidder.getCash())
                out << "Please bid an amount of money that you have ($" << bidder.getCash() << ")." << endl;
            } else {
                placeBid(bidder, amt);
            }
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
