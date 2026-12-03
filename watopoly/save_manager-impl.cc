module SaveManager;

import <string>;
import <fstream>;
import Game;
import Board;
import Square;
import Ownable;
import Player;
import AcademicBuilding;
import Monopoly;


using namespace std;

bool SaveManager::save(Game &game, const string &filename, ostream &out) {

    // getting the file to save code in
    ofstream file{filename};
    if (!file) {
        out << "Could not open " << filename << " to save the game." << endl;
        return false;
    }

    int numPlayers = game.getNumPlayers();
    int savedPlayers = 0;
    //counting nonbankrupted players
    for (int i = 0; i < numPlayers; i++) {
        if (!game.getPlayer(i).getBankrupt()) {
            savedPlayers++; // iterate through players and add to savedPlayers if not bankrupt
        }
    }
    file << savedPlayers << endl;

    int currPlayerKey = game.getCurrentPlayerIndex();

    // adding the players to the file

    for (int i = 0; i < numPlayers; i++) {
        int playerKey = (currPlayerKey + i) % numPlayers;

        Player &player = game.getPlayer(playerKey);
        if (player.getBankrupt()) {
            continue; // not saving any bankrupt players - not needed
        }

        // adding player to file
        file << player.getName() << " " << player.getPiece() << " " << player.getTimsCups() << " " << player.getCash() << " " << player.getPosition();

        // if player is on square 10 - dc tims line
        if (player.getPosition() == 10) {
            if (player.getInTimsLine()) {
                file << " 1 " << player.getTurnsInTimsLine();
            } else {
                file << " 0";
            }
        }
        file << endl;
    }

    // adding the properties to the file

    Board &board = game.getBoard();
    for (int i = 0; i < board.getSize(); i++) {
        Square &square = board.getSquare(i);
        Ownable *property = dynamic_cast<Ownable *>(&square);
        if(property == nullptr) {
            continue; // any squares that are not ownable do not need to be saved
        }

        // loc
        file << property->getName() << " "; 

        //owner
        if (property->getOwner() == nullptr) {
            file << "BANK";
        } else {
            file << property->getOwner()->getName();
        }
        file << " ";
        
        //improvements
        if(property->isMortgaged()) {
            file << -1;
        } else {
            AcademicBuilding *building = dynamic_cast<AcademicBuilding *>(property);

            if (building != nullptr) {
                file << building->getImprovements();
            } else {
                file << 0;
            }
        }
        file << endl;
    }

    file.close();

    if(!file) {
        out << "An error occurred while saving the game." << endl;
        return false;
    }
    return true;
}

bool SaveManager::load(Game &game, const string &filename, ostream &out) {
    ifstream file{filename};

    if(!file) {
        out << "Could not open " << filename << "." << endl;
        return false;
    }

    if (game.getNumPlayers() != 0) {
        out << "Cannot load into a game with existing players." << endl;
        return false;
    }

    // loading the players from the file

    int numPlayers;
    if(!(file >> numPlayers) || numPlayers <= 0 || numPlayers > 6) {
        out << "Invalid number of players." << endl;
        return false;
    }

    int totalCups = 0;

    for (int i = 0; i < numPlayers; ++i) {
        string name;
        char piece;
        int timsCups;
        int cash;
        int position;
        bool inTimsLine = false;
        int turnsInTimsLine = 0;

        if (!(file >> name >> piece >> timsCups >> cash >> position)) {
            out << "Invalid player data." << endl;
            return false;
        }

        if (position < 0 || position >= game.getBoard().getSize()) {
            out << "Invalid player position." << endl;
            return false;
        }

        if (timsCups < 0 || timsCups > 4 || totalCups + timsCups > 4) {
            out << "Invalid Tims Cup count." << endl;
            return false;
        }

        totalCups += timsCups;

        if (position == 10) {
            int inLine;
            
            if (!(file >> inLine) || (inLine != 0 && inLine != 1)) {
                out << "Invalid Tims Line status." << endl;
                return false;
            }

            if (inLine == 1) {
                inTimsLine = true;
                
                if (!(file >> turnsInTimsLine) || turnsInTimsLine < 0 || turnsInTimsLine > 3) {
                    out << "Invalid Tims Line turn count." << endl;
                    return false;
                }
            }
        }

        game.addPlayer(name, piece, cash, position, timsCups, inTimsLine, turnsInTimsLine);

    }

    // property loading stuff:
    Board &board = game.getBoard();

    for (int i = 0; i < board.getSize(); ++i) {
        Square &square = board.getSquare(i);
        Ownable *property = dynamic_cast<Ownable *>(&square);

        if (property == nullptr) {
            continue;
        }
        string propertyName;
        string ownerName;
        int improvements;

        if (!(file >> propertyName >> ownerName >> improvements)) {
            out << "Invalid property data." << endl;
            return false;
        }

        if (propertyName != property->getName()) {
            out << "Unexpected property: " << propertyName << endl;
            return false;
        }

        AcademicBuilding *building = dynamic_cast<AcademicBuilding *>(property);

        if (building != nullptr) {
            if (improvements < -1 || improvements > 5) {
                out << "Invalid improvements count." << endl;
                return false;
            }
        } else if (improvements != -1 && improvements != 0) {
            out << "Invalid improvements for non-academic property." << endl;
            return false;
        }

        // prop wonehship
        if (ownerName == "BANK") {
            property->setOwner(nullptr);
        } else {
            Player *owner = nullptr;

            for (int j = 0; j < game.getNumPlayers(); ++j) {
                if (game.getPlayer(j).getName() == ownerName) {
                    owner = &game.getPlayer(j);
                    break;
                }
            }

            if (owner == nullptr) {
                out << "Invalid property owner: " << ownerName << endl;
                return false;
            }

            property->setOwner(owner);
        }

        // restore mortgage status;
        property->setMortgaged(improvements == -1);

        // improvements
        if (building != nullptr) {
            if(improvements == -1) {
                building->setImprovements(0);
            } else {
            building->setImprovements(improvements);
            }
        }
    }
    
    return true;
} 
