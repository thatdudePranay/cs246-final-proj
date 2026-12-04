export module SaveManager;

import <iostream>;
import <string>;
import Game;

using namespace std;

export class SaveManager {

  public:
  bool save(Game &game, const string &filename, ostream &out);  // had to make adjustments to save/load return type and params since no GameError
  bool load(Game &game, const string &filename, ostream &out); 
};
