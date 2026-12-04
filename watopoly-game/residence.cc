export module Residence;

import <string>;
import Ownable;
import GameContext;

using namespace std;

export class Residence : public Ownable {

  protected:
    int calculateFee(GameContext &game) const override;

  public:
    Residence(const string &name, int position);

};
