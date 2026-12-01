export module Game;

import <memory>;
import <optional>;
import <string>;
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
import GameError;
import Residence;
import Gym;
import Square;

using namespace std;

export class Game : public Subject, public GameContext {
    Board board; 
    vector<unique_ptr<Player>> players;
    TurnController turnController;
    RandomGenerator randomGenerator;
    Economy economy; 
    optional<Auction> activeAuction;

    public:
        Game(int playerCount);  
        
        // func to add players into vector, and also into the turnController stuff
        void addPlayer(const string &name, char piece);

        // Big 5 are not needed, Game will never be moved/copied, destructor is default
        Game(const Game& other) = delete;
        Game(Game&& other) = delete;
        Game& operator=(const Game& other) = delete;
        Game& operator=(Game&& other) = delete;
        ~Game() = default; 

        void roll();
        void roll(int die1, int die2);
        void nextTurn();
        void movePlayer(Player &player, int steps);
        void sendToTims(Player &player); 
        void awardMoney(Player &player, int amount);
        void requestPayment(Player &player, int amount);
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
