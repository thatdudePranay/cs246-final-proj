export module Player;
import <string>;

using namespace std;

export const int MAX_TIMS_CUPS = 4;

export class Player{
    string name;
    char piece; 
    int cash;
    int position;
    int timsCups;
    bool inTimsLine;
    int turnsInTimsLine;
    bool bankrupt;
    static inline int totalTimsCups = 0;

    // copying a Player would duplicate its cups without updating totalTimsCups
    // because we dont want these and also dont want to use the word del-youknowwhat
    // cuz we want the bonus marks, we need to disable the move and copy constructor/operator
    // so we put em in private field as per the cppreference

    // See cppreference, "The rule of three/five/zero", Rule of three: https://en.cppreference.com/cpp/language/rule_of_three
    // "Classes that manage non-copyable resources through copyable handles may have 
    //      to declare copy assignment and copy constructor private and not provide their definitions"
    Player(const Player&);
    Player& operator=(const Player&);

    public:

    // Constructor for new game
    Player(const string& name, char piece);
    
    // Constructor for saved game cuz it has more saved info
    Player(const string& name, char piece, int cash, int position,
        int timsCups, bool inTimsLine, int turnsInTimsLine);

    // Need custom destructor to decrement static totalTimsCups on destruction, also remove copy/move
    ~Player();

    // Getter functions
    const string &getName() const;
    char getPiece() const;
    int getCash() const;
    int getPosition() const;
    int getTimsCups() const;
    bool getInTimsLine() const;
    int getTurnsInTimsLine() const;
    bool getBankrupt() const;
    static int getTotalTimsCups();

    // Setter functions
    void setPosition(int newPosition);
    void receiveMoney(int amount);
    bool payMoney(int amount); // False if player lacks cash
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
