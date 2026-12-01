export module Auction;

import Player;
import Ownable;
import <string>;
import <vector>;

using namespace std;


export class Auction {
    Ownable &property;          
    vector<Player *> bidders;   

    Player *highestBidder;      
    int highestBid;

    size_t turn;  // has to be size_t instead of int bc type of bidders.size() is size_t              

    void nextBidder();         

  public:
    Auction(Ownable &property, const vector<Player *> &bidders);

    // getters
    Player *getBidder() const;
    Player *getWinner() const;   
    int getWinningBid() const;

    Player *getHighestBidder() const;  
    string getPropertyName() const;

    bool isOver() const;

    // UML funcs
    void placeBid(Player &player, int amount);   
    void withdraw(Player &player);    // if player doesn't bid            

    void bidding(istream &in, ostream &out);

};
