export module AcademicBuilding;

import <string>;
import <vector>;
import Ownable;
import GameContext;

using namespace std;

const int TUITION_TIERS = 5;

export class AcademicBuilding : public Ownable {
    int improvements;
    int improvementCost;
    vector<int> tuition(TUITION_TIERS);

  protected:
    int calculateFee(GameContext &game) const override;

  public:
    AcademicBuilding(const string &name, int position, int purchaseCost, int improvementCost, const vector<int> &tuition);
    int getImprovements() const override;
    int getImprovementCost() const;
    
    void buildImprovement() override;
    void sellImprovement();
};
