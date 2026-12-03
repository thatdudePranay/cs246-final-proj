module TurnController;

TurnController::TurnController(): currentPlayerIndex{0}, consecutiveDoubles{0}, canRoll{true} {}

int TurnController::getCurrentPlayerIndex() const {
    return currentPlayerIndex;
}

bool TurnController::rollAllowed() const {
    return canRoll;
}

void TurnController::stopRolling() {
    canRoll = false;
}

int TurnController::getPendingTimsMove() const {
    return pendingTimsMove;
}

void TurnController::clearPendingTimsMove() {
    pendingTimsMove = -1;
}

int TurnController::processRoll(int die1, int die2) {
    if (die1 == die2) {
        consecutiveDoubles++;

        if (consecutiveDoubles == 3) {
            canRoll = false;
            return ROLL_GO_TO_TIMS;
        }

        return ROLL_MOVE_AGAIN;
    }

    canRoll = false;
    return ROLL_MOVE_END;
}

void TurnController::addPlayer(Player &player) {
    players.push_back(&player);
}

void TurnController::advanceTurn() {
    int playerCount = players.size();
    do {
        currentPlayerIndex = (currentPlayerIndex + 1) % playerCount;
    } while (players[currentPlayerIndex]->getBankrupt());

    consecutiveDoubles = 0;
    canRoll = true;
}

int TurnController::resolveTimsRoll(Player &player, int die1, int die2) {
    canRoll = false;

    if (die1 == die2) {
        // Rolled a double, they can leave
        player.leaveTimsLine();
        return TIMS_LEAVE_AND_MOVE;
    } else {
        // Did not roll a double, count that as failed
        player.recordFailedTimsRoll();
    }

    if (player.getTurnsInTimsLine() == 3) {
        pendingTimsMove = die1 + die2;
        // Third failed roll, must pay or do cup
        return TIMS_MUST_PAY_OR_USE_CUP;
    }

    return TIMS_STAY; // Stay in line
}
