export module Economy;

import <vector>;
import <string>;
import AcademicBuilding;
import Board;
import Player;
import Ownable;

import namespace std;

export namespace Economy {
    struct BankruptcyResult {
        std::vector<Ownable *> propToAuction;
        std::vector<Ownable *> mortPropTransfer;
    };

    // A null creditor means the bank
    bool tryPayment(Player &payer, int amount, Player *creditor = nullptr);
    // Lists price so we can use for both auction and normal purchase
    bool buyProperty(Player &buyer, Ownable &property, int price);

    bool mortgage(Player &owner, Ownable &property);
    // Use the reduced price when unmortgaging immediately after an auction transfer
    bool unmortgage(Player &owner, Ownable &property, bool afterAuction = false);

    // Buying and selling improvements
    bool buyImprovement(Player &owner, AcademicBuilding &building, const Board &board);
    bool sellImprovement(Player &owner, AcademicBuilding &building);

    // Trading
    bool tradePropertyForCash(Player &seller, Player &buyer, Ownable &property, int price, const Board &board);
    bool swapProperties(Player &first, Ownable &firstProp, Player &second, Ownable &secondProp, const Board &board);

    // List of all owned properties and networth of that
    vector<const Ownable *> getOwnedProperties(const Player &owner, const Board &board);
    int calculateNetWorth(const Player &owner, const Board &board);

    BankruptcyResult settleBankruptcy(Player &debtor, Player *creditor, Board &board);
}
