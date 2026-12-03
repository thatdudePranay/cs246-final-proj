export module Player;
import <string>;

using namespace std;

const int TIMSLINEPOS = 10;
// export using Money = long long;
export const int MAX_TIMS_CUPS = 4;

export class Player{
    string name;
    char piece; 
    Money cash;
    int position;
    int timsCups;
    bool inTimsLine;
    int turnsInTimsLine;
    bool bankrupt;
    static inline int totalTimsCups = 0;

    public:

    // Constructor for new game
    Player(const string& name, char piece);
    
    // Constructor for saved game cuz it has more saved info
    Player(const string& name, char piece, Money cash, int position,
        int timsCups, bool inTimsLine, int turnsInTimsLine);

    // Need custom destructor to decrement static totalTimsCups on destruction, also delete copy/move
    ~Player();
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;
    Player(Player&&) = delete;
    Player& operator=(Player&&) = delete;

    // Getter functions
    const string &getName() const;
    char getPiece() const;
    Money getCash() const;
    int getPosition() const;
    int getTimsCups() const;
    bool getInTimsLine() const;
    int getTurnsInTimsLine() const;
    bool getBankrupt() const;
    static int getTotalTimsCups();

    // Setter functions
    void setPosition(int newPosition);
    void receiveMoney(Money amount);
    bool payMoney(Money amount); // False if player lacks cash
    void setBankrupt(bool status);

    // Cup usage/gainage
    bool receiveCup(); // False if the game already has four cups
    bool useCup();

    // Functions that Player owns to do tims stuff
    void enterTimsLine();
    void recordFailedTimsRoll();
    void leaveTimsLine();

    // Needs to be implemented after board is made
    // int calculateNetWorth(const Board& board) const;
};
