module TurnController;

import Player;

TurnController::TurnController(): currentPlayerIndex{0}, consecutiveDoubles{0}, canRoll{true} {}

int TurnController::getCurrentPlayerIndex() const {
    return currentPlayerIndex;
}

bool TurnController::rollAllowed() const {
    return canRoll;
}

bool TurnController::canEndTurn() const {
    return !canRoll && !hasPendingTimsMove();
}

bool TurnController::canLeaveTims(const Player &player) const {
    return player.getInTimsLine() && (canRoll || hasPendingTimsMove());
}

bool TurnController::hasPendingTimsMove() const {
    return pendingTimsMove >= 0;
}

void TurnController::clearPendingTimsMove() {
    pendingTimsMove = -1;
}

void TurnController::sendToTims(Player &player) {
    player.enterTimsLine();
    canRoll = false;
}

long long TurnController::releaseFromTims(Player &player) {
    const long long steps = pendingTimsMove;
    clearPendingTimsMove();
    player.leaveTimsLine();
    return steps;
}

TurnController::RollOutcome TurnController::processRoll(Player &player, int die1, int die2) {
    const long long steps = static_cast<long long>(die1) + die2;
    if (player.getInTimsLine()) {
        canRoll = false;
        if (die1 == die2) {
            releaseFromTims(player);
            return {RollAction::move, steps};
        }

        player.recordFailedTimsRoll();
        if (player.getTurnsInTimsLine() == 3) {
            pendingTimsMove = steps;
        }
        return {RollAction::stay, 0};
    }

    if (die1 == die2) {
        if (++consecutiveDoubles == 3) {
            canRoll = false;
            return {RollAction::sendToTims, 0};
        }
    } else {
        canRoll = false;
    }
    return {RollAction::move, steps};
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

