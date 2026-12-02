export module TurnController;

import <vector>;
import Player;

using namespace std;

export class TurnController {
    int currentPlayerIndex;
    int consecutiveDoubles;
    bool canRoll;
    vector<Player*> players;
    long long pendingTimsMove = -1;

    public:
        static const int TIMS_FEE = 50;
        enum class RollAction { stay, move, sendToTims };
        struct RollOutcome {
            RollAction action;
            long long steps;
        };

        TurnController(); // Constructor, Big 5 is not needed

        // Getters and Setter
        int getCurrentPlayerIndex() const;
        bool rollAllowed() const;
        bool canEndTurn() const;
        bool canLeaveTims(const Player &player) const;
        bool hasPendingTimsMove() const;
        void clearPendingTimsMove();
        void sendToTims(Player &player);
        long long releaseFromTims(Player &player);

        RollOutcome processRoll(Player &player, int die1, int die2);

        // Game owns the players, these pointers only let us track turns
        void addPlayer(Player &player);

        // Selects the next nonbankrupt player and resets turn state
        void advanceTurn();

};
