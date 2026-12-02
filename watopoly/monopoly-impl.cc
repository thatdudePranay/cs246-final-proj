module Monopoly;

import <string>;
import Ownable;
import Player;

using namespace std;

Monopoly::Monopoly(const string &name) : name{name}, properties{} {}

void Monopoly::addProperty(Ownable *property) {
    properties.push_back(property);
}

string Monopoly::getName() const {
    return name;
}

bool Monopoly::isOwnedBy(const Player &player) const {
    if (properties.size() < 2 || properties.size() > 3) {
        return false;
    }
    for (auto property : properties) {
        if (property->getOwner() != &player) {
            return false;
        }
    }
    return true;
}
