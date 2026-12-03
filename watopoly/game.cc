export module Game;

import <memory>;
import <optional>;
import <string>;
import <vector>;
import Auction;
import Board;
import GameContext;
import Ownable;
import Player;
import RandomGenerator;
import Subject;
import TurnController;
import Residence;
import Gym;
import Square;

using namespace std;

export class Game : public Subject, public GameContext {
    Board board; 
    vector<unique_ptr<Player>> players;
    TurnController turnController;
    RandomGenerator randomGenerator;
    optional<Auction> activeAuction;
    vector<string> messages;

    public:
        Game(int playerCount);  
        
        // func to add players into vector, and also into the turnController stuff
        void addPlayer(const string &name, char piece);

        // funcs used for the SaveManager module
        void addPlayer(const string &name, char piece, int cash, int position, int timsCups, bool inTimsLine, int turnsInTimsLine);
        Board& getBoard();
        int getNumPlayers() const;
        Player& getPlayer(int i);
        int getCurrentPlayerIndex() const;
        
        const vector<unique_ptr<Player>> &getPlayers() const;
        const Board &getBoard() const;
        void addMessage(const string &message) override;
        const vector<string> &getMessages() const;
        void clearMessages();

        void roll();
        void roll(int die1, int die2);
        void nextTurn();
        bool tryAwardCup(Player &player) override;
        void movePlayer(Player &player, int steps);
        void sendToTims(Player &player); 
        void awardMoney(Player &player, int amount);
        void requestPayment(Player &player, int amount);
        int randomInt(int low, int high) override;
        int countResidencesOwned(const Player &player) const override;
        int countGymsOwned(const Player &player) const override; 
        int rollDie() override;

        bool isOver() const;
        string currentPlayerName() const;
        string winnerName() const;

        void trade(const string &name, const string &give, const string &receive);
        void improve(const string &property, const string &action);
        void mortgage(const string &property);
        void unmortgage(const string &property);
        void bankrupt();
        void assets();
        void all();
        void save(const string &filename);

};
