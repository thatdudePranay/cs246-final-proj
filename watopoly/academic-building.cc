export module AcademicBuilding;

import <string>;
import <vector>;
import Ownable;
import GameContext;
import Monopoly;

using namespace std;

export class AcademicBuilding : public Ownable {
    int improvements;
    int improvementCost;
    vector<int> tuition;
    Monopoly *monopoly;

  protected:
    int calculateFee(GameContext &game) const override;

  public:
    AcademicBuilding(const string &name, int position, int purchaseCost, int improvementCost, const vector<int> &tuition);
    int getImprovements() const override;
    int getImprovementCost() const;
    
    void buildImprovement() override;
    void sellImprovement();
    void setImprovements(int count);

    Monopoly *getMonopoly() const;
    void setMonopoly(Monopoly *monopoly);
};
