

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

    // getting the file to save code in
    ofstream file{filename};
    if (!file) {
        out < "Could not open " << filename << " to save the game." << endl;
        return false;
    }

    int numPlayers = game.getNumPlayers();
    int savedPlayers = 0;
    for (int i = 0; i < numPlayers; i++) {
        if (!(game.getPlayer(i).getBankrupt())) {
            savedPlayers++; // iterate through players and add to savedPlayers if not bankrupt
        }
    }
    file << savedPlayers << endl;
    

    
}

void load(Game &game, const string &filename); 
