export module Unownable;

import <string>;
import Square;

using namespace std;

export class Unownable : public Square {
  public:
    Unownable(const string &name, int position);
    ~Unownable() override = default;
};
