module Board;

import <algorithm>;
import CollectOsap;
import Gym;
import Ownable;
import Player;
import Residence;
import Square;

using namespace std;

Board::Board() {
    // vector cap for 40 elements
    squares.reserve(40);

    // so here we'd instantiate all 40 squares
    // the ownable and unownable types
    // ideally in position order

    // something like this:
    // squares.push_back(make_unique<CollectOsap>(/* args */));
    // squares.push_back(make_unique<AcademicBuilding>(/* args */));
    // squares.push_back(make_unique<SLC>(/* args */));
}

Square &Board::getSquare(int position) {
    return *squares.at(position);
}

const Square &Board::getSquare(int position) const {
    return *squares.at(position);
}

int Board::getSize() const {
    return squares.size();
}

Ownable *Board::getOwnable(int position) {
    return dynamic_cast<Ownable *>(&getSquare(position));
}

Ownable *Board::findProperty(const string &name) {
    for (const auto &square : squares) {
        if (square->getName() == name) {
            return dynamic_cast<Ownable *>(square.get());
        }
    }
    return nullptr;
}

vector<const Ownable *> Board::getOwnedProperties(const Player &owner) const {
    vector<const Ownable *> properties;
    for (const auto &square : squares) {
        const auto *property = dynamic_cast<const Ownable *>(square.get());
        if (property != nullptr && property->getOwner() == &owner) {
            properties.push_back(property);
        }
    }
    return properties;
}

int Board::countResidencesOwned(const Player &owner) const {
    const auto properties = getOwnedProperties(owner);
    return count_if(properties.begin(), properties.end(), [](const Ownable *property) {
        return dynamic_cast<const Residence *>(property) != nullptr;
    });
}

int Board::countGymsOwned(const Player &owner) const {
    const auto properties = getOwnedProperties(owner);
    return count_if(properties.begin(), properties.end(), [](const Ownable *property) {
        return dynamic_cast<const Gym *>(property) != nullptr;
    });
}

Board::Movement Board::calculateMovement(int position, long long steps) const {
    const int size = getSize();
    if (size == 0) {
        return {-1, 0};
    }

    const int destination = static_cast<int>((position + steps % size + size) % size);
    long long passes = 0;
    if (steps > 0) {
        // Landing on OSAP is paid by the square itself.
        passes = (steps - 1) / size + (position + (steps - 1) % size) / size;
    }
    return {destination, OSAP_AWARD * passes};
}
