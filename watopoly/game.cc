export module Game;

import <memory>;
import <optional>;
import <string>;
import <vector>;
import Auction;
import Board;
import Economy;
import GameContext;
import Player;
import RandomGenerator;
import Subject;
import TurnController;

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
};
