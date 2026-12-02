export module Auction;

import Player;
import Ownable;
import <string>;
import <vector>;
import <iostream>;
import <memory>;

using namespace std;


export class Auction {
    Ownable &property;          
    vector<Player *> bidders;   

    Player *highestBidder;      
    Money highestBid;

    size_t turn;  // has to be size_t instead of int bc type of bidders.size() is size_t              

    void nextBidder();         

  public:
    Auction(Ownable &property, const vector<Player *> &bidders);

    // getters
    Player *getBidder() const;
    Player *getWinner() const;   
    Money getWinningBid() const;

    bool isOver() const;

    bool placeBid(Player &player, Money amount);
    bool withdraw(Player &player);

    void bidding(istream &in, ostream &out);

};

export class AuctionQueue {
    vector<Player *> players;
    vector<Ownable *> pending;
    unique_ptr<Auction> active;

  public:
    void addPlayer(Player &player);
    void enqueue(const vector<Ownable *> &properties);
    bool hasPending() const;
    Auction *getActive();
    void finish();
};
