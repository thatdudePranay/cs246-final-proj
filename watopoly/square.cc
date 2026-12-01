export module Square;

import <string>;
import GameContext;
import Player;

using namespace std;

export class Square {
    string name;
    int position;

  public: 
    Square(const string &name, int position);
    string getName() const;
    int getPosition() const;
    virtual void action(GameContext &game, Player &player) = 0;
    virtual ~Square() = default;
};
