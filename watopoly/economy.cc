export module Economy;

import <vector>;
import <string>;
import AcademicBuilding;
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
    };

    // A null creditor means the bank
    bool tryPayment(Player &payer, int amount, Player *creditor = nullptr);
    // Lists price so we can use for both auction and normal purchase
    bool buyProperty(Player &buyer, Ownable &property, int price);

    // The transfer fee is paid separately before an immediate unmortgage
    int mortgageFee(const Ownable &property);
    bool mortgage(Player &owner, Ownable &property);
    bool unmortgage(Player &owner, Ownable &property, bool immediatelyAfterTransfer = false);

    // Helper func if any of the buildings in the monopoly of that building have improvements 
    bool canTradeBuilding(const Ownable &property, const Board &board);

    // Buying and selling improvements
    bool buyImprovement(Player &owner, AcademicBuilding &building, const Board &board);
    bool sellImprovement(Player &owner, AcademicBuilding &building);

    // Check whether an offer can be shown
    bool canTradePropertyForCash(Player &seller, Player &buyer, Ownable &property, int price, const Board &board);
    bool canSwapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board);

    // Execute an accepted offer
    void tradePropertyForCash(Player &seller, Player &buyer, Ownable &property, int price, const Board &board);
    void swapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board);

    // Helper function that finds all owned properties by a player
    vector<const Ownable *> getOwnedProperties(const Player &owner, const Board &board);

    // Finds the networth of a player
    int calculateNetWorth(const Player &owner, const Board &board);

    BankruptcyResult settleBankruptcy(Player &debtor, Player *creditor, Board &board);
}
