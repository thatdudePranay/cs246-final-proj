module AcademicBuilding;

using namespace std;

AcademicBuilding::AcademicBuilding(const string &name, int position, int purchaseCost, int improvementCost, const vector<int> tuition(TUITION_TIERS))
    : Ownable{name, position, purchaseCost}, 
    improvements{0}, improvementCost{improvementCost}, tuition{tuition} {}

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
    return tuition[improvements];
}
