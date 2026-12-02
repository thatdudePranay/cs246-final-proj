export module Economy;

import <vector>;
import Board;
import Player;
import Ownable;

using namespace std;

export namespace Economy {
    struct BankruptcyResult {
        // Used for auction, all properties are not mortgaged and w/o improvements
        std::vector<Ownable *> propToAuction;

        // Used for bankruptcy in case of other player, used to calculate how much feels they must pay
        std::vector<Ownable *> mortPropTransfer;
        Money mortgageFees = 0;
    };

    struct TradeOffer {
        Player *offerer;
        Player *recipient;
        Ownable *give;     // nullptr if the offerer gives cash
        Ownable *receive;  // nullptr if the offerer requests cash
        Money cash;
    };

    struct TuitionOffer {
        Money flat;
        Money percentage;
    };

    enum class MortgageTransferResult { needsPayment, offerUnmortgage, complete };

    // A null creditor means the bank
    bool tryPayment(Player &payer, Money amount, Player *creditor = nullptr);
    // Lists price so we can use for both auction and normal purchase
    bool buyProperty(Player &buyer, Ownable &property, Money price);

    // The transfer fee is paid separately before an immediate unmortgage
    int mortgageFee(const Ownable &property);
    bool mortgage(Player &owner, Ownable &property);
    bool unmortgage(Player &owner, Ownable &property, bool immediatelyAfterTransfer = false);
    MortgageTransferResult processMortgageTransfer(Player &recipient, Ownable &property,
                                                   bool feePaid);

    // Helper func if any of the buildings in the monopoly of that building have improvements 
    bool canTradeBuilding(const Ownable &property, const Board &board);

    // Buying and selling improvements
    bool changeImprovement(Player &owner, Ownable &property, bool buy);

    // Check whether an offer can be shown
    bool canTrade(const TradeOffer &offer, const Board &board);
    bool applyTrade(const TradeOffer &offer, const Board &board,
                    vector<Ownable *> &mortgagedTransfers);

    bool canTradePropertyForCash(Player &seller, Player &buyer, Ownable &property, Money price, const Board &board);
    bool canSwapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board);

    // Execute an accepted offer
    void tradePropertyForCash(Player &seller, Player &buyer, Ownable &property, Money price, const Board &board);
    void swapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board);

    // Finds the networth of a player
    Money calculateNetWorth(const Player &owner, const Board &board);
    TuitionOffer quoteTuition(const Player &player, const Board &board);

    bool canDeclareBankruptcy(const Player &debtor, Money amountOwed);
    BankruptcyResult settleBankruptcy(Player &debtor, Player *creditor, Board &board);
}
