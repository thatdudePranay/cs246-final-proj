export module AcademicBuilding;

import <string>;
import <vector>;
import Ownable;
import GameContext;
import Monopoly;

using namespace std;

const int TUITION_TIERS = 6;

export class AcademicBuilding : public Ownable {
    int improvements;
    int improvementCost;
    vector<int> tuition(TUITION_TIERS);
    Monopoly *monopoly;

  protected:
    int calculateFee(GameContext &game) const override;

  public:
    AcademicBuilding(const string &name, int position, int purchaseCost, int improvementCost, const vector<int> &tuition);
    int getImprovements() const override;
    int getImprovementCost() const;
    
    void buildImprovement() override;
    void sellImprovement();

    Monopoly *getMonopoly() const;
    void setMonopoly(Monopoly *monopoly);
};
