export module TurnController;

import <vector>;
import Player;

using namespace std;

export class TurnController {
    int currentPlayerIndex;
    int consecutiveDoubles;
    bool canRoll;
    vector<Player*> players;
    int pendingTimsMove = -1; // when they at third turn and must leave someway, then they move this amnt

    public:
        // static constants for the functions to use, so its not magic nums
        static const int ROLL_GO_TO_TIMS = -1;
        static const int ROLL_MOVE_END = 0;
        static const int ROLL_MOVE_AGAIN = 1;
        static const int TIMS_STAY = 0;
        static const int TIMS_LEAVE_AND_MOVE = 1;
        static const int TIMS_MUST_PAY_OR_USE_CUP = 2;

        TurnController(); // Constructor, Big 5 is not needed

        // Getters and Setter
        int getCurrentPlayerIndex() const;
        bool rollAllowed() const;
        // Helper to stop from rolling, for e.g. if u land on a square that sends u to tims
        void stopRolling();
        int getPendingTimsMove() const;
        void clearPendingTimsMove();

        // Return -1 if the player goes to Tims, 0 if the player advances, 1 is the player rolls again (use the consts ig)
        int processRoll(int die1, int die2);

        // Game owns the players, these pointers only let us track turns
        void addPlayer(Player &player);

        // Selects the next nonbankrupt player and resets turn state
        void advanceTurn();

        // Only call when the current player is already in DC Timsline
            // 0: stays in Tims Line, turn ends
            // 1: leaves and moves by the dice total
            // 2: third failed roll, must pay or use a cup, then move
        int resolveTimsRoll(Player &player, int die1, int die2);

};
