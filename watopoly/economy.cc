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
        int mortgageFees = 0;
    };

    struct TradeOffer {
        Player *offerer;
        Player *recipient;
        Ownable *give;     // nullptr if the offerer gives cash
        Ownable *receive;  // nullptr if the offerer requests cash
        int cash;
    };

    struct TuitionOffer {
        int flat;
        int percentage;
    };

    const int MORTGAGE_TRANSFER_NEEDS_PAYMENT = 0;
    const int MORTGAGE_TRANSFER_OFFER_UNMORTGAGE = 1;
    const int MORTGAGE_TRANSFER_COMPLETE = 2;

    // A null creditor means the bank
    bool tryPayment(Player &payer, int amount, Player *creditor = nullptr);
    // Lists price so we can use for both auction and normal purchase
    bool buyProperty(Player &buyer, Ownable &property, int price);

    // The transfer fee is paid separately before an immediate unmortgage
    int mortgageFee(const Ownable &property);
    bool mortgage(Player &owner, Ownable &property);
    bool unmortgage(Player &owner, Ownable &property, bool immediatelyAfterTransfer = false);
    int processMortgageTransfer(Player &recipient, Ownable &property, bool feePaid);
    
    // Helper func if any of the buildings in the monopoly of that building have improvements 
    bool canTradeBuilding(const Ownable &property, const Board &board);

    // Buying and selling improvements
    bool changeImprovement(Player &owner, Ownable &property, bool buy);

    // Check whether an offer can be shown
    bool canTrade(const TradeOffer &offer, const Board &board);
    bool applyTrade(const TradeOffer &offer, const Board &board, vector<Ownable *> &mortgagedTransfers);
    bool canTradePropertyForCash(Player &seller, Player &buyer, Ownable &property, int price, const Board &board);
    bool canSwapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board);

    // Execute an accepted offer
    void tradePropertyForCash(Player &seller, Player &buyer, Ownable &property, int price, const Board &board);
    void swapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board);

    // Finds the networth of a player
    int calculateNetWorth(const Player &owner, const Board &board);
    TuitionOffer quoteTuition(const Player &player, const Board &board);

    bool canDeclareBankruptcy(const Player &debtor, int amountOwed);
    BankruptcyResult settleBankruptcy(Player &debtor, Player *creditor, Board &board);


    // New class to deal with all the troubles associated with debt
    class DebtManager {
        struct MortgageTransfer {
            Ownable *property;
            Player *recipient;
        };

        vector<MortgageTransfer> mortgageTransfers; // list of properties and recripients of mortgage transfers
        Player *paymentDebtor;
        Player *paymentCreditor;
        int amountOwed;
        bool mortgageFeePaid;

        Player *mortgageFeeDebtor() const;

    public:
        DebtManager();
    
        void requestPayment(Player &player, int amount, Player *creditor);
        Player *tryPayDebt();

        Player *getPaymentDebtor() const;
        Player *getPaymentCreditor() const;
        int getAmountOwed() const;

        void queueMortgageTransfers(const vector<Ownable *> &properties);
        const Ownable *getMortgageTransfer() const;
        bool answerMortgageTransfer(bool unmortgageProperty);
        void clearBankruptPlayer(Player &player);
    };
}
