export module Gym;

import <string>;
import Ownable;
import GameContext;

using namespace std;

export class Gym : public Ownable {
  protected:
    int calculateFee(GameContext &game) const override;

  public:
    Gym(const string &name, int position);

};
