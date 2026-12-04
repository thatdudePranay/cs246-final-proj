export module Game;

import <memory>;
import <string>;
import <utility>;
import <vector>;
import Auction;
import Board;
import Economy;
import GameContext;
import Ownable;
import Player;
import RandomGenerator;
import Subject;
import TurnController;
import Residence;
import Gym;
import Square;
import AcademicBuilding;

using namespace std;

export class Game : public Subject, public GameContext {
    Board board;
    vector<unique_ptr<Player>> players;
    TurnController turnController;
    RandomGenerator randomGenerator;
    Ownable *offeredProperty = nullptr; // property being offered at a time
    Economy::TradeOffer pendingTrade{};
    Economy::TuitionOffer pendingTuition{0, -1};
    Economy::DebtManager debts;    
    AuctionQueue auctions;

    // Messages
    vector<string> messages;

    public:
        // getter/finder for finding the property
        Ownable *findProperty(const string &name); 
        bool hasPendingDecision() const;
        Player &actingPlayer();
        void tryPayDebt();
        void completeTimsRelease(Player &player);

        Game(int playerCount);  
        
        // func to add players into vector, and also into the turnController stuff
        void addPlayer(const string &name, char piece);

        // funcs used for the SaveManager module
        void addPlayer(const string &name, char piece, int cash, int position, int timsCups, bool inTimsLine, int turnsInTimsLine);
        
        // Getters for SaveManager module
        Board& getBoard();
        int getNumPlayers() const;
        Player& getPlayer(int i);
        int getCurrentPlayerIndex() const; // basically a wrapper around turncontroller
        
        // Stuff for the display
        const vector<unique_ptr<Player>> &getPlayers() const;
        const Board &getBoard() const;
        void addMessage(const string &message) override;
        const vector<string> &getMessages() const;
        void clearMessages() override;
        void refreshDisplays() override;

        // A bunch of core gameplay stuff
        void roll();
        void roll(int die1, int die2);
        bool hasRollRemaining() const;
        void nextTurn();
        bool tryAwardCup(Player &player) override;
        void movePlayer(Player &player, int steps) override;
        void awardMoney(Player &player, int amount) override;
        void requestPayment(Player &player, int amount, Player *creditor) override;
        int randomInt(int low, int high) override;
        int countResidencesOwned(const Player &player) const override;
        int countGymsOwned(const Player &player) const override; 
        int rollDie() override;

        // Tims stuff
        static constexpr int TIMS_FEE = 50;
        void sendToTims(Player &player); 
        bool leaveTims(bool useCup);
        bool hasPendingTimsMove() const;

        // A bunch of funcs for dealing with buying offers 
        // getter and setter for dealing with purchaseOffer
        const Ownable *getPurchaseOffer() const;
        void offerPurchase(int position) override;
        bool buyOfferedProperty();
        void declineOfferedProperty();

        void offerTuitionChoice(Player &player) override;
        const Economy::TuitionOffer &getTuitionOffer() const;
        void payTuition(bool payPercentage);

        // Auction stuff, getter and setter
        Auction *getActiveAuction();
        void finishAuction();

        // Check if exactly 1 player remains
        bool isOver() const;

        // Getters for getting the current player name and winner names
        string currentPlayerName() const;
        string winnerName() const;

        // These are basically all wrapper functions that game use, has some other barebone checks stuff
        // but will then use like economy's stuff fr fr fr
        void trade(const Economy::TradeOffer &offer);        
        const Player *getTradeRecipient() const;
        const Economy::TradeOffer &getTradeOffer() const;
        void answerTrade(bool accept);
        void improve(const string &property, const string &action);
        void mortgage(const string &property);
        void unmortgage(const string &property);
        void bankrupt();
        const Player *getPaymentDebtor() const;
        const Player *getPaymentCreditor() const;
        int getAmountOwed() const;
        const Ownable *getMortgageTransfer() const;
        bool answerMortgageTransfer(bool unmortgageProperty);

        // wrapper to savemanager stuff
        // void save(const string &filename);
};
