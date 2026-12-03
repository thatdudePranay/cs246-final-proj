module Board;

import <algorithm>;
import CollectOsap;
import Gym;
import Ownable;
import Player;
import Residence;
import Square;
import <memory>;
import <vector>;
import <string>;
import <utility>;

import AcademicBuilding;
import Residence;
import Gym;

import CollectOsap;
import TimsLine;
import GoToTims;
import GooseNesting;
import PayTuition;
import CoopFee;
import SLC;
import NeedlesHall;

using namespace std;

namespace {
    const int NUM_SQUARES = 40;
    const int NUM_MONOPOLIES = 8;
}

Board::Board() {
    // vector cap for 40 elements
    squares.reserve(NUM_SQUARES);
    monopolies.reserve(NUM_MONOPOLIES);

    // now we add on each monopoly block
    monopolies.push_back(make_unique<Monopoly>("Arts1"));
    monopolies.push_back(make_unique<Monopoly>("Arts2"));
    monopolies.push_back(make_unique<Monopoly>("Eng"));
    monopolies.push_back(make_unique<Monopoly>("Health"));
    monopolies.push_back(make_unique<Monopoly>("Env"));
    monopolies.push_back(make_unique<Monopoly>("Sci1"));
    monopolies.push_back(make_unique<Monopoly>("Sci2"));
    monopolies.push_back(make_unique<Monopoly>("Math"));

    // pointers here so wen can accesss em easier
    Monopoly *arts1 = monopolies[0].get();
    Monopoly *arts2 = monopolies[1].get();
    Monopoly *eng = monopolies[2].get();
    Monopoly *health = monopolies[3].get();
    Monopoly *env = monopolies[4].get();
    Monopoly *sci1 = monopolies[5].get();
    Monopoly *sci2 = monopolies[6].get();
    Monopoly *math = monopolies[7].get();

    // Bottom row: posn 0-9

    squares.push_back(make_unique<CollectOsap>(0));
    addAcademicBuilding("AL", 1, 40, 50, {2, 10, 30, 90, 160, 250}, arts1);
    squares.push_back(make_unique<SLC>(2));
    addAcademicBuilding("ML", 3, 60, 50, {4, 20, 60, 180, 320, 450}, arts1);
    squares.push_back(make_unique<Tuition>(4));
    squares.push_back(make_unique<Residence>("MKV", 5));
    addAcademicBuilding("ECH", 6, 100, 50, {6, 30, 90, 270, 400, 550}, arts2);
    squares.push_back(make_unique<NeedlesHall>(7));
    addAcademicBuilding("PAS", 8, 100, 50, {6, 30, 90, 270, 400, 550}, arts2);
    addAcademicBuilding("HH", 9, 120, 50, {8, 40, 100, 300, 450, 600}, arts2);

    // Left side: posn 10-19

    squares.push_back(make_unique<TimsLine>(10));
    addAcademicBuilding("RCH", 11, 140, 100, {10, 50, 150, 450, 625, 750}, eng);
    squares.push_back(make_unique<Gym>("PAC", 12));
    addAcademicBuilding("DWE", 13, 140, 100, {10, 50, 150, 450, 625, 750}, eng);
    addAcademicBuilding("CPH", 14, 160, 100, {12, 60, 180, 500, 700, 900}, eng);
    squares.push_back(make_unique<Residence>("UWP", 15));
    addAcademicBuilding("LHI", 16, 180, 100, {14, 70, 200, 550, 750, 950}, health);
    squares.push_back(make_unique<SLC>(17));
    addAcademicBuilding("BMH", 18, 180, 100, {14, 70, 200, 550, 750, 950}, health);
    addAcademicBuilding("OPT", 19, 200, 100, {16, 80, 220, 600, 800, 1000}, health);

    // Top row: posn 20-29
    squares.push_back(make_unique<GooseNesting>(20));
    addAcademicBuilding("EV1", 21, 220, 150, {18, 90, 250, 700, 875, 1050}, env);
    squares.push_back(make_unique<NeedlesHall>(22));
    addAcademicBuilding("EV2", 23, 220, 150, {18, 90, 250, 700, 875, 1050}, env);
    addAcademicBuilding("EV3", 24, 240, 150, {20, 100, 300, 750, 925, 1100}, env);
    squares.push_back(make_unique<Residence>("V1", 25));
    addAcademicBuilding("PHYS", 26, 260, 150, {22, 110, 330, 800, 975, 1150}, sci1);
    addAcademicBuilding("B1", 27, 260, 150, {22, 110, 330, 800, 975, 1150}, sci1);
    squares.push_back(make_unique<Gym>("CIF", 28));
    addAcademicBuilding("B2", 29, 280, 150, {24, 120, 360, 850, 1025, 1200}, sci1);

    // Right side: posn 30-39
    squares.push_back(make_unique<GoToTims>(30));
    addAcademicBuilding("EIT", 31, 300, 200, {26, 130, 390, 900, 1100, 1275}, sci2);
    addAcademicBuilding("ESC", 32, 300, 200, {26, 130, 390, 900, 1100, 1275}, sci2);
    squares.push_back(make_unique<SLC>(33));
    addAcademicBuilding("C2", 34, 320, 200, {28, 150, 450, 1000, 1200, 1400}, sci2);
    squares.push_back(make_unique<Residence>("REV", 35));
    squares.push_back(make_unique<NeedlesHall>(36));
    addAcademicBuilding("MC", 37, 350, 200, {35, 175, 500, 1100, 1300, 1500}, math);
    squares.push_back(make_unique<CoopFee>(38));
    addAcademicBuilding("DC", 39, 400, 200, {50, 200, 600, 1400, 1700, 2000}, math);
}

void Board::addAcademicBuilding(const string &name, int position, int purchaseCost, int improvementCost, const vector<int> &tuition, Monopoly *monopoly) {
    auto building = make_unique<AcademicBuilding>(name, position, purchaseCost, improvementCost, tuition);
    building->setMonopoly(monopoly);
    monopoly->addProperty(building.get());
    squares.push_back(std::move(building));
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
    // iterate thru all suqares, fnid which square matches the given square name
    for (const auto &square : squares) {
        if (square->getName() == name) {
            return dynamic_cast<Ownable *>(square.get());
        }
    }
    return nullptr;
}

vector<const Ownable *> Board::getOwnedProperties(const Player &owner) const {
    // iterate thru all squares in board
    vector<const Ownable *> properties;
    for (const auto &square : squares) {

        // cast to see if the property is ownabled
        const auto *property = dynamic_cast<const Ownable *>(square.get());
        
        // if the owner is this user, add to list
        if (property != nullptr && property->getOwner() == &owner) {
            properties.push_back(property);
        }
    }
    return properties;
}

int Board::countResidencesOwned(const Player &owner) const {
    // Find all owned properties, see how many res r owned
    const auto properties = getOwnedProperties(owner);
    return count_if(properties.begin(), properties.end(), [](const Ownable *property) {
        return dynamic_cast<const Residence *>(property) != nullptr;
    });
}

int Board::countGymsOwned(const Player &owner) const {
    // Find all owned properties, see how many gyms r owned
    const auto properties = getOwnedProperties(owner);
    return count_if(properties.begin(), properties.end(), [](const Ownable *property) {
        return dynamic_cast<const Gym *>(property) != nullptr;
    });
}

Board::Movement Board::calculateMovement(int position, int steps) const {
    const int size = getSize();
    if (size == 0) {
        return {-1, 0};
    }

    // find the destination and then see if it passes OSAP square
    const int destination = ((position + steps % size + size) % size);
    int passes = 0;
    if (steps > 0) {
        // Landing on OSAP is paid by the square itself
        passes = (steps - 1) / size + (position + (steps - 1) % size) / size;
    }
    return {destination, OSAP_AWARD * passes};
}
Board::~Board() = default;
