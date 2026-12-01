

module SaveManager;

import <string>;
import <fstream>;
import Game;
import Board;
import Square;
import Ownable;
import Player;

import AcademicBuilding;


using namespace std;

bool SaveManager::save(Game &game, const string &filename, ostream &out) {

    ofstream file{filename};
    while (!file) {
        throw GameError{"Please try again with a valid filename."};
    }
}

void load(Game &game, const string &filename); 
