module AcademicBuilding;

import <string>;
import <vector>;
import GameContext;
import Monopoly;
import Ownable;

using namespace std;

AcademicBuilding::AcademicBuilding(const string &name, int position, int purchaseCost, int improvementCost, const vector<int> &tuition)
    : Ownable{name, position, purchaseCost}, improvements{0}, improvementCost{improvementCost}, tuition{tuition}, monopoly{nullptr} {}

int AcademicBuilding::getImprovements() const {
    return improvements;
}

int AcademicBuilding::getImprovementCost() const {
    return improvementCost;
}

void AcademicBuilding::buildImprovement() {
    if(improvements < 5) {
        improvements++;
    }
}

void AcademicBuilding::sellImprovement() {
    if(improvements > 0) {
        improvements--;
    } 
}

int AcademicBuilding::calculateFee(GameContext &game) const {
     if (improvements == 0 &&monopoly != nullptr && getOwner() != nullptr && monopoly->isOwnedBy(*getOwner())) {
        return tuition[0] * 2;
    }
    return tuition[improvements];
}

Monopoly *AcademicBuilding::getMonopoly() const {
    return monopoly;
}

void AcademicBuilding::setMonopoly(Monopoly *monopoly) {
    this->monopoly = monopoly;
}

void AcademicBuilding::setImprovements(int count) {
    improvements = count;
}
