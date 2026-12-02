export module Monopoly;

import <string>;
import <vector>;
import Ownable;
import Player;

using namespace std;

export class Monopoly : public Ownable {
    string name;
    vector <Ownable*> properties;

  public:
    Monopoly(const string &name);
    void addProperty(Ownable *property);
    bool isOwnedBy(const Player &player) const;
    string getName() const;
};
