
export module GraphicsDisplay;

import <string>;
import Observer;
import Game;
import Square;
import xwindow;

using namespace std;

export class GraphicsDisplay : public Observer {
    const Game &game;
    Xwindow window;

    void clearCanvas();

    void getTileCoordinates(int position, int &x, int &y) const;

    void drawSquare(const Square &square);
    void drawPlayers();
    void drawLogo();
    void drawMessages();
    void drawCurrentTurn();
    void drawMonopolyLegend();
    void drawString(int x, int y, std::string msg, int colour, int fontSize);

    int getMonopolyColour(const string &name) const;
    int getPlayerColour(int playerIndex) const;

public:
    GraphicsDisplay(const Game &game);

    void notify() override;
    void render();

    ~GraphicsDisplay() override = default;
};
