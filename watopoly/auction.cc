export module Auction;

import Player;
import Ownable;
import <iostream>;
import <string>;
import <vector>;

using namespace std;

// Runs one auction for one property.
// Players take turns: each one either bids more than the current highest bid,
// or withdraws. When only the highest bidder is left, they win and pay their bid.
export class Auction {
    Ownable &property;          // what's being sold
    vector<Player *> bidders;   // players still in the auction (Game owns them, so raw pointers)
    Player *highestBidder;      // nullptr until someone bids
    int highestBid;
    size_t turn;                // index in bidders of whose turn it is

    void nextBidder();          // moves the turn on, skipping whoever is currently winning

  public:
    Auction(Ownable &property, const vector<Player *> &bidders);

    // The two moves from our UML
    void placeBid(Player &player, int amount);   // throws GameError if the bid isn't allowed
    void withdraw(Player &player);               // throws GameError if they can't withdraw

    bool isOver() const;
    Player *getCurrentBidder() const;
    Player *getWinner() const;   // nullptr if everyone withdrew
    int getHighestBid() const;

    // Asks players for bids until the auction ends, then gives the property to the winner
    void run(istream &in, ostream &out);
};
