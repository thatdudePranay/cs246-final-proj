import <iostream>;
import <sstream>;
import <string>;
import Board;
import CommandInterpreter;
import Economy;
import Game;
import Observer;
import Ownable;
import Player;
import Square;
import TurnController;

using namespace std;

int checks = 0;
int failures = 0;

void check(bool passed, const string &name) {
    ++checks;
    cout << (passed ? "PASS " : "FAIL ") << name << '\n';
    if (!passed) {
        ++failures;
    }
}

void addPlayers(Game &game) {
    game.addPlayer("Goose", 'G');
    game.addPlayer("Bus", 'B');
}

// Force specific event outcomes and gym dice through the existing virtual methods.
class TestGame : public Game {
public:
    int cupDraw = 1;
    int eventDraw = 1;
    int die = 3;

    TestGame() : Game{2} {}

    int randomInt(int, int high) override {
        if (high == 100) {
            return cupDraw;
        }
        return eventDraw;
    }

    int rollDie() override {
        return die;
    }
};

void testMovement() {
    Game game{2};
    addPlayers(game);
    Player &goose = game.getPlayer(0);
    Board &board = game.getBoard();

    check(board.getSize() == 40, "Board has 40 squares");

    const Board::Movement back = board.calculateMovement(0, -3);
    check(back.destination == 37 && back.osapBonus == 0,
          "Backward movement wraps without paying OSAP");

    const Board::Movement laps = board.calculateMovement(38, 83);
    check(laps.destination == 1 && laps.osapBonus == 600,
          "Multiple passes earn $200 each");

    goose.setPosition(39);
    game.movePlayer(goose, 1);
    check(goose.getPosition() == 0 && goose.getCash() == 1700,
          "Landing on OSAP pays exactly once");

//     game.movePlayer(goose, 2);
//     check(goose.getPosition() == 2 && goose.getCash() == 1700,
//           "Moving from OSAP does not award another $200");

    goose.setPosition(39);
    game.movePlayer(goose, 2);
    check(goose.getPosition() == 1 && goose.getCash() == 1900,
          "Passing OSAP pays exactly once");
}

class MessageLog : public Observer {
    const Game &game;

public:
    string text;

    explicit MessageLog(const Game &game) : game{game} {}

    void notify() override {
        for (const auto &message : game.getMessages()) {
            text += message;
            text += '\n';
        }
    }
};

void testCommandsAndTrade() {
    Game game{2};
    addPlayers(game);
    istringstream input{
        "roll 1 junk\n"
        "roll 1 2\n"
        "wrong\n"
        "buy\n"
        "trade Bus ML 100\n"
        "reject\n"
        "trade Bus ML 100\n"
        "accept\n"
        "next\n"
        "assets\n"
        "all\n"
    };

    MessageLog messages{game};
    game.attach(&messages);
    CommandInterpreter commands{game, input, true};
    commands.run();
    game.detach(&messages);

    const string &log = messages.text;
    check(log.find("Enter two nonnegative integers.") != string::npos,
          "Malformed dice are rejected");
    check(log.find("Please enter buy or decline.") != string::npos,
          "Invalid purchase reply leaves the offer pending");

    Ownable *ml = game.findProperty("ML");
    check(ml != nullptr && ml->getOwner() == &game.getPlayer(1),
          "ML was purchased and then traded to Bus");
    check(game.getPlayer(0).getCash() == 1540 && game.getPlayer(1).getCash() == 1400,
          "Rejected trade moves no cash; accepted trade moves $100");
    check(game.getCurrentPlayerIndex() == 1, "Next advances to Bus");
    check(log.find("Goose has $1540.") != string::npos &&
          log.find("Bus has $1400.") != string::npos,
          "Assets commands show the final balances");
}

void testAuction() {
    Game game{2};
    addPlayers(game);
    istringstream input{"roll 1 2\ndecline\n5000\n65\nwithdraw\nnext\n"};

    MessageLog messages{game};
    game.attach(&messages);
    CommandInterpreter commands{game, input, true};
    commands.run();
    game.detach(&messages);

    check(messages.text.find("Please bid an amount of money that you have ($1500).") != string::npos,
          "Unaffordable bids are reported");
    check(messages.text.find("Goose wins ") != string::npos,
          "Auction winner is displayed");

    Ownable *ml = game.findProperty("ML");
    check(ml != nullptr && ml->getOwner() == &game.getPlayer(0),
          "Declined property goes to the winning bidder");
    check(game.getPlayer(0).getCash() == 1435,
          "Auction charges the winning bid of $65");
    check(game.getActiveAuction() == nullptr, "Completed auction is cleared");
}

void testRentAndImprovements() {
    TestGame game;
    addPlayers(game);
    Player &owner = game.getPlayer(0);
    Player &visitor = game.getPlayer(1);
    Board &board = game.getBoard();
    Square &al = board.getSquare(1);
    al.setOwner(&owner);

    game.improve("AL", "buy");
    check(al.getImprovements() == 0, "Improvement requires the full monopoly");
    board.getSquare(3).setOwner(&owner);

    al.action(game, visitor);
    check(visitor.getCash() == 1496, "Unimproved monopoly doubles AL rent");

    game.improve("AL", "buy");
    check(al.getImprovements() == 1 && owner.getCash() == 1454,
          "Buying an improvement costs $50");
    al.action(game, visitor);
    check(visitor.getCash() == 1486, "Improved AL charges $10 rent");

    game.mortgage("AL");
    check(!al.isMortgaged(), "A building with improvements cannot be mortgaged");
    game.improve("AL", "sell");
    check(al.getImprovements() == 0 && owner.getCash() == 1489,
          "Selling an improvement returns $25");

    game.mortgage("AL");
    check(al.isMortgaged() && owner.getCash() == 1509, "Mortgage pays $20");
    al.action(game, visitor);
    check(visitor.getCash() == 1486, "Mortgaged property collects no rent");
    game.unmortgage("AL");
    check(!al.isMortgaged() && owner.getCash() == 1485,
          "Unmortgaging costs principal plus the fee");

    board.getSquare(5).setOwner(&owner);
    board.getSquare(15).setOwner(&owner);
    board.getSquare(5).action(game, visitor);
    check(visitor.getCash() == 1436, "Two residences charge $50 rent");

    board.getSquare(12).setOwner(&owner);
    board.getSquare(28).setOwner(&owner);
    board.getSquare(12).action(game, visitor);
    check(visitor.getCash() == 1376, "Two gyms charge 10 times the dice total");
}

void testTuitionAndFees() {
    Game game{2};
    addPlayers(game);
    Player &goose = game.getPlayer(0);
    Board &board = game.getBoard();
    board.getSquare(1).setOwner(&goose);

    board.getSquare(4).action(game, goose);
    const Economy::TuitionOffer &quote = game.getTuitionOffer();
    check(quote.flat == 300 && quote.percentage == 154, "Tuition quotes both amounts");
    game.payTuition(true);
    check(goose.getCash() == 1346 && game.getTuitionOffer().percentage == -1,
          "Percentage tuition uses the quote and clears the offer");

    board.getSquare(4).action(game, goose);
    game.payTuition(false);
    check(goose.getCash() == 1046, "Flat tuition charges $300");

    board.getSquare(38).action(game, goose);
    check(goose.getCash() == 896, "Co-op Fee charges $150");

    board.getSquare(20).action(game, goose);
    check(!game.getMessages().empty() && goose.getCash() == 896,
          "Goose Nesting records a message without charging cash");
}

void testTims() {
    TurnController turns;
    check(turns.processRoll(1, 1) == TurnController::ROLL_MOVE_AGAIN,
          "First doubles allow another roll");
    check(turns.processRoll(2, 2) == TurnController::ROLL_MOVE_AGAIN,
          "Second doubles allow another roll");
    check(turns.processRoll(3, 3) == TurnController::ROLL_GO_TO_TIMS &&
          !turns.rollAllowed(), "Third doubles send the player to Tims");

    Game game{2};
    game.addPlayer("Goose", 'G', 30, 10, 0, true, 2);
    game.addPlayer("Bus", 'B');
    Player &goose = game.getPlayer(0);
    game.getBoard().getSquare(3).setOwner(&goose);

    game.roll(1, 2);
    check(game.hasPendingTimsMove(), "Third failed Tims roll saves the move");
    game.nextTurn();
    check(game.getCurrentPlayerIndex() == 0, "Pending Tims choice blocks next");
    game.leaveTims(false);
    check(game.getAmountOwed() == 50 && goose.getInTimsLine(),
          "Unpaid Tims fee becomes a $50 debt");

    game.mortgage("ML");
    check(game.getPaymentDebtor() == nullptr && !goose.getInTimsLine() &&
          goose.getPosition() == 13 && goose.getCash() == 10,
          "Paying Tims debt resumes the saved move");

    Game cupGame{2};
    cupGame.addPlayer("Goose", 'G', 1500, 10, 1, true, 2);
    cupGame.addPlayer("Bus", 'B');
    Player &cupOwner = cupGame.getPlayer(0);
    cupGame.roll(1, 2);
    check(cupGame.leaveTims(true) && cupOwner.getPosition() == 13 &&
          cupOwner.getTimsCups() == 0 && cupOwner.getCash() == 1500,
          "Using a cup releases the player without charging cash");
}

void testTransferDebt() {
    Game game{2};
    game.addPlayer("Goose", 'G');
    game.addPlayer("Bus", 'B', 0, 0, 0, false, 0);
    Player &goose = game.getPlayer(0);
    Player &bus = game.getPlayer(1);
    Ownable *al = game.findProperty("AL");
    if (al == nullptr) {
        check(false, "AL exists for the mortgage-transfer test");
        return;
    }

    al->setOwner(&goose);
    al->setMortgaged(true);
    game.trade(Economy::TradeOffer{&goose, &bus, al, nullptr, 0});
    game.answerTrade(true);
    check(al->getOwner() == &bus && game.getPaymentDebtor() == &bus &&
          game.getAmountOwed() == 4, "Mortgage transfer charges the recipient $4");

    bus.receiveMoney(24);
    game.tryPayDebt();
    check(game.getMortgageTransfer() == al && bus.getCash() == 20,
          "Paying the fee opens the unmortgage choice");
    check(game.answerMortgageTransfer(true) && !al->isMortgaged() &&
          bus.getCash() == 0, "Immediate unmortgage charges only the $20 principal");

    game.requestPayment(bus, 10, &goose);
    bus.receiveMoney(10);
    game.tryPayDebt();
    check(game.getPaymentDebtor() == nullptr && goose.getCash() == 1510,
          "Ordinary debt pays the correct creditor on retry");
}

void testBankruptcy() {
    Game game{3};
    game.addPlayer("Goose", 'G', 10, 0, 0, false, 0);
    game.addPlayer("Bus", 'B');
    game.addPlayer("Car", 'C');
    Player &goose = game.getPlayer(0);
    Square &al = game.getBoard().getSquare(1);
    al.setOwner(&goose);
    al.setMortgaged(true);

    game.requestPayment(goose, 100, nullptr);
    game.bankrupt();
    check(goose.getBankrupt() && goose.getCash() == 0,
          "Bankruptcy drains the debtor's cash");
    check(al.getOwner() == nullptr && !al.isMortgaged() &&
          game.getActiveAuction() != nullptr, "Bank takes and auctions the property");
    check(game.getCurrentPlayerIndex() == 1 && !game.isOver(),
          "Turn advances after bankruptcy when two players remain");

    Game finalGame{2};
    finalGame.addPlayer("Goose", 'G', 10, 0, 1, false, 0);
    finalGame.addPlayer("Bus", 'B');
    Player &debtor = finalGame.getPlayer(0);
    Player &creditor = finalGame.getPlayer(1);
    Square &ml = finalGame.getBoard().getSquare(3);
    ml.setOwner(&debtor);
    finalGame.requestPayment(debtor, 100, &creditor);
    finalGame.bankrupt();
    check(ml.getOwner() == &creditor && creditor.getCash() == 1510 &&
          creditor.getTimsCups() == 1, "Player creditor receives assets and cups");
    check(finalGame.isOver() && finalGame.winnerName() == "Bus",
          "Last remaining player wins");
}

void testRandomEvents() {
    struct CashCase {
        int draw;
        int change;
    };
    const CashCase needles[] = {
        {1, -200}, {2, -200}, {3, -100}, {6, -100},
        {7, -50}, {12, -50}, {13, 25}, {24, 25},
        {25, 50}, {30, 50}, {31, 100}, {34, 100},
        {35, 200}, {36, 200}
    };

    for (const CashCase &test : needles) {
        TestGame game;
        game.addPlayer("Goose", 'G');
        game.eventDraw = test.draw;
        Player &goose = game.getPlayer(0);
        game.getBoard().getSquare(7).action(game, goose);
        check(goose.getCash() == 1500 + test.change,
              "Needles Hall draw " + to_string(test.draw));
    }

    struct MoveCase {
        int draw;
        int destination;
        int cash;
    };
    const MoveCase slc[] = {
        {1, 14, 1500}, {4, 15, 1500}, {8, 16, 1500},
        {12, 18, 1500}, {15, 19, 1500}, {19, 20, 1500},
        {23, 10, 1500}, {24, 0, 1700}
    };

    for (const MoveCase &test : slc) {
        TestGame game;
        game.addPlayer("Goose", 'G', 1500, 17, 0, false, 0);
        game.eventDraw = test.draw;
        Player &goose = game.getPlayer(0);
        game.getBoard().getSquare(17).action(game, goose);
        check(goose.getPosition() == test.destination && goose.getCash() == test.cash &&
              goose.getInTimsLine() == (test.draw == 23),
              "SLC draw " + to_string(test.draw));
    }

    TestGame game;
    game.addPlayer("Goose", 'G');
    game.cupDraw = 37;
    Player &goose = game.getPlayer(0);
    game.getBoard().getSquare(7).action(game, goose);
    check(goose.getTimsCups() == 1 && goose.getCash() == 1500,
          "Winning a cup takes the place of the square's cash event");

    for (int i = 0; i < 3; ++i) {
        game.tryAwardCup(goose);
    }
    check(!game.tryAwardCup(goose) && goose.getTimsCups() == 4,
          "The game caps the number of Tims cups at four");
}

void testAuctionWithoutWinner() {
    Game game{2};
    addPlayers(game);
    istringstream input{"roll 1 2\ndecline\nwithdraw\nwithdraw\nnext\n"};
    CommandInterpreter commands{game, input, true};
    commands.run();

    Ownable *ml = game.findProperty("ML");
    check(ml != nullptr && ml->getOwner() == nullptr,
          "All bidders withdrawing leaves ML with the bank");
    check(game.getPlayer(0).getCash() == 1500 &&
          game.getPlayer(1).getCash() == 1500,
          "An auction with no winner charges nobody");
    check(game.getActiveAuction() == nullptr,
          "An auction with no winner clears the queue");
}

void testKeepTransferredMortgage() {
    Game game{2};
    game.addPlayer("Goose", 'G', 0, 0, 0, false, 0);
    game.addPlayer("Bus", 'B', 0, 0, 0, false, 0);
    Player &goose = game.getPlayer(0);
    Player &bus = game.getPlayer(1);
    Ownable *al = game.findProperty("AL");
    if (al == nullptr) {
        check(false, "AL exists for the mortgage-transfer test");
        return;
    }

    al->setOwner(&goose);
    al->setMortgaged(true);
    game.requestPayment(goose, 10, nullptr);
    game.trade(Economy::TradeOffer{&goose, &bus, al, nullptr, 0});
    game.answerTrade(true);

    check(game.getPaymentDebtor() == &bus && game.getAmountOwed() == 4,
          "Mortgage transfer fee takes priority over ordinary debt");

    bus.receiveMoney(14);
    goose.receiveMoney(10);
    game.tryPayDebt();

    check(game.getMortgageTransfer() == al && goose.getCash() == 10,
          "Ordinary debt waits while the mortgage choice is open");
    check(!game.answerMortgageTransfer(true) &&
          game.getMortgageTransfer() == al && bus.getCash() == 10,
          "An unaffordable unmortgage leaves the choice open");

    check(game.answerMortgageTransfer(false) && al->isMortgaged() &&
          al->getOwner() == &bus && game.getPaymentDebtor() == nullptr &&
          goose.getCash() == 0 && bus.getCash() == 10,
          "Keeping the mortgage resumes ordinary debt without another fee");
}

void testSkipBankruptPlayer() {
    Game game{3};
    addPlayers(game);
    game.addPlayer("Car", 'C');
    game.getPlayer(1).setBankrupt(true);

    game.roll(1, 2);
    game.buyOfferedProperty();
    game.nextTurn();

    check(game.currentPlayerName() == "Car", "Next skips a bankrupt player");
}

int main() {
    testMovement();
    testCommandsAndTrade();
    testAuction();
    testRentAndImprovements();
    testTuitionAndFees();
    testTims();
    testTransferDebt();
    testBankruptcy();
    testRandomEvents();
    testAuctionWithoutWinner();
    testKeepTransferredMortgage();
    testSkipBankruptPlayer();

    cout << '\n' << (checks - failures) << '/' << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}