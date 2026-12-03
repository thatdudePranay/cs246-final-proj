export module Display;

import <iostream>;
import <string>;
import <vector>;

import Observer;
import Game;
import Square;

using namespace std;

export class Display : public Observer {
    // Allows DIsplay to access Game without directly copying or modifying
    const Game &game;
    vector<string> canvas;
    // reset the character canvas
    void clearCanvas();
    // converts board posn into visual coords
    void getTileCoordinates(int position, int &row, int &col) const;
    // draws boarders, property names, improv, and mortages
    void drawSquare(const Square &square);
    //  populate the players
    void drawPlayers();
    // draw the constant watopoly logo
    void drawLogo();
    // to draw boarded message panel 
    void drawMessages() const;
    // to write strings n shi to canvas
    void writeText(int row, int col, const string &text);

  public:
    Display(const Game &game);
    // recieve notifications from game    
    void notify() override;
    // just our drawing func
    // calls other funcs to as a whole render the game
    void render();
    ~Display() override = default;
};
