
module GraphicsDisplay;

import <string>;
import <array>;

import Board;
import Player;
import Ownable;
import AcademicBuilding;
import Monopoly;

using namespace std;

namespace {
    constexpr int TILE_WIDTH = 85;
    constexpr int TILE_HEIGHT = 60;
    constexpr int BOARD_SIDE = 11;
    constexpr int MARGIN = 10;

    constexpr int BOARD_WIDTH = BOARD_SIDE * TILE_WIDTH;
    constexpr int BOARD_HEIGHT = BOARD_SIDE * TILE_HEIGHT;

    constexpr int MESSAGE_HEIGHT = 160;

    constexpr int WINDOW_WIDTH = BOARD_WIDTH + 2 * MARGIN;
    constexpr int MESSAGE_Y = BOARD_HEIGHT + 2 * MARGIN;
    constexpr int WINDOW_HEIGHT = MESSAGE_Y + MESSAGE_HEIGHT + MARGIN;

    constexpr int PANEL_WIDTH = 600;
    constexpr int PANEL_X = (WINDOW_WIDTH - PANEL_WIDTH) / 2;

    constexpr int LOGO_Y = 115;
    constexpr int LOGO_HEIGHT = 115;

    constexpr int TURN_Y = 255;
    constexpr int TURN_HEIGHT = 140;
    constexpr int LEGEND_Y = 430;
}

GraphicsDisplay::GraphicsDisplay(const Game &game) : game{game}, window{WINDOW_WIDTH, WINDOW_HEIGHT} {}

void GraphicsDisplay::clearCanvas() {
    window.fillRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, Xwindow::Charcoal);
    window.fillRectangle(MARGIN, MARGIN, BOARD_WIDTH, BOARD_HEIGHT, Xwindow::BoardGreen);
}

int GraphicsDisplay::getPlayerColour(int playerIndex) const {
    const array<int, 8> colours{
        Xwindow::Green,
        Xwindow::Blue,
        Xwindow::Red,
        Xwindow::Orange,
        Xwindow::Magenta,
        Xwindow::Yellow,
        Xwindow::Cyan,
        Xwindow::Brown
    };

    return colours[playerIndex % colours.size()];
}

void GraphicsDisplay::getTileCoordinates(int position, int &x, int &y) const {
    int row;
    int col;

    if (position <= 10) {
        row = 10;
        col = 10 - position;
    } else if (position <= 20) {
        row = 20 - position;
        col = 0;
    } else if (position <= 30) {
        row = 0;
        col = position - 20;
    } else {
        row = position - 30;
        col = 10;
    }
    x = MARGIN + col * TILE_WIDTH;
    y = MARGIN + row * TILE_HEIGHT;
}

int GraphicsDisplay::getMonopolyColour(const string &name) const {
    if (name == "Arts1") return Xwindow::Brown;
    if (name == "Arts2") return Xwindow::Cyan;
    if (name == "Eng") return Xwindow::Magenta;
    if (name == "Health") return Xwindow::Orange;
    if (name == "Env") return Xwindow::Red;
    if (name == "Sci1") return Xwindow::Yellow;
    if (name == "Sci2") return Xwindow::Green;
    if (name == "Math") return Xwindow::Blue;

    return Xwindow::White;
}


void GraphicsDisplay::drawSquare(const Square &square) {
    int x;
    int y;

    getTileCoordinates(square.getPosition(), x, y);

    // Black outer rectangle creates the border.
    window.fillRectangle(x, y, TILE_WIDTH, TILE_HEIGHT, Xwindow::Black);
    // White interior.
    window.fillRectangle(x + 1, y + 1, TILE_WIDTH - 2, TILE_HEIGHT - 2, Xwindow::TileCream);
    const AcademicBuilding *building = dynamic_cast<const AcademicBuilding*>(&square);

    // Draw the monopoly colour bar.
    if (building != nullptr && building->getMonopoly() != nullptr) {

        int colour = getMonopolyColour(building->getMonopoly()->getName());
        window.fillRectangle(x + 1, y + 1, TILE_WIDTH - 2, 12, colour);
        // da improvement ticks
        int improvements = building->getImprovements();

        for (int i = 0; i < improvements && i < 5; ++i) {
            int improvementX = x + 5 + i * 15;
            window.fillRectangle(improvementX, y + 2, 11, 10, Xwindow::Black);
            window.fillRectangle(improvementX + 1, y + 3, 9, 8, Xwindow::White);
        }
    }

    // Draw the square name.
    string name = square.getName();
    if (name.size() <= 12) {
        window.drawString(x + 4, y + 27, name);
    } else {
        size_t split = name.rfind(' ', 12);

        if (split != string::npos) {
            window.drawString(x + 4, y + 24, name.substr(0, split));
            window.drawString(x + 4, y + 35, name.substr(split + 1, 12));
        } else {
            window.drawString(x + 4, y + 24, name.substr(0, 12));
            window.drawString(x + 4, y + 35, name.substr(12, 12));
        }
    }

    // mortgage status.
    const Ownable *property = dynamic_cast<const Ownable*>(&square);

    if (property != nullptr && property->isMortgaged()) {
        window.fillRectangle(x + 4, y + 30, TILE_WIDTH - 8, 14, Xwindow::MortgageRed);
        window.drawString(x + 28, y + 41,"MORT",Xwindow::White, 12);
    }
}


void GraphicsDisplay::drawPlayers() {
    array<int, 40> occupied{};

    const auto &players = game.getPlayers();

    for (int i = 0; i < static_cast<int>(players.size()); ++i) {
        const Player &player = *players[i];

        int position = player.getPosition();

        if (position < 0 || position >= 40) {
            continue;
        }

        int x;
        int y;

        getTileCoordinates(position, x, y);
        int offset = occupied[position]++;
        if (offset >= 8) { continue; }
        int pieceX = x + 3 + offset * 10;
        int pieceY = y + TILE_HEIGHT - 14;
        int colour = getPlayerColour(i);
        window.fillRectangle(pieceX, pieceY, 9, 12, Xwindow::Black);
        window.fillRectangle(pieceX + 1, pieceY + 1, 7, 10, colour);
        window.drawString(pieceX + 1, pieceY + 10, string(1, player.getPiece()));
    }
}

void GraphicsDisplay::drawLogo() {
    window.fillRectangle(PANEL_X, LOGO_Y, PANEL_WIDTH, LOGO_HEIGHT, Xwindow::Gold);
    window.fillRectangle(PANEL_X + 3, LOGO_Y + 3, PANEL_WIDTH - 6, LOGO_HEIGHT - 6, Xwindow::Charcoal);
    int centreX = PANEL_X + PANEL_WIDTH / 2;
    window.drawString(centreX - 100,LOGO_Y + 30, "UNIVERSITY OF WATERLOO", Xwindow::Gold, 16);
    window.drawString(centreX - 48, LOGO_Y + 80, "WATOPOLY", Xwindow::White, 24);
    // da gold outline
    window.fillRectangle(centreX - 85, LOGO_Y + 93, 170, 3, Xwindow::Gold);
}

void GraphicsDisplay::drawCurrentTurn() {
    // Outer border
    window.fillRectangle(PANEL_X, TURN_Y,PANEL_WIDTH, TURN_HEIGHT, Xwindow::ForestGreen);
    // Panel interior
    window.fillRectangle(PANEL_X + 1, TURN_Y + 1,PANEL_WIDTH - 2, TURN_HEIGHT - 2,Xwindow::TileCream);
    // Header
    window.fillRectangle(PANEL_X, TURN_Y, PANEL_WIDTH, 30, Xwindow::ForestGreen);
    window.drawString(PANEL_X + 15, TURN_Y + 21, "CURRENT TURN", Xwindow::White, 16);

    const auto &players = game.getPlayers();

    if (players.empty()) {
        window.drawString(PANEL_X + 15, TURN_Y + 65, "Waiting for players...");
        return;
    }

    int currentIndex = game.getCurrentPlayerIndex();

    if (currentIndex < 0 || currentIndex >= static_cast<int>(players.size())) {
        return;
    }

    const Player &player = *players[currentIndex];

    int colour = getPlayerColour(currentIndex);

    // Player piece
    window.fillRectangle(PANEL_X + 20, TURN_Y + 45, 42, 42, colour);
    window.drawString(PANEL_X + 35, TURN_Y + 73, string(1, player.getPiece()), Xwindow::Black, 24);
    // Player name
    window.drawString(PANEL_X + 80, TURN_Y + 65, player.getName(), Xwindow::Charcoal, 16);
    // Current position
    int position = player.getPosition();
    if (position >= 0 && position < game.getBoard().getSize()) {
        string squareName =
            game.getBoard().getSquare(position).getName();

        window.drawString(
            PANEL_X + 80, TURN_Y + 85,
            "Position: " + squareName
        );
    }

    // Cash balance
    window.drawString(PANEL_X + PANEL_WIDTH - 165, TURN_Y + 58, "CASH BALANCE");

    window.drawString(PANEL_X + PANEL_WIDTH - 165, TURN_Y + 85, "$" + to_string(player.getCash()), Xwindow::Charcoal, 24);

    // Input instructions
    window.drawString(PANEL_X + 20, TURN_Y + 120, "Enter your next command in the terminal.");
}

void GraphicsDisplay::drawMonopolyLegend() {
    const array<string, 8> groupNames{
        "Arts1",
        "Arts2",
        "Eng",
        "Health",
        "Env",
        "Sci1",
        "Sci2",
        "Math"
    };

    const array<string, 8> displayNames{
        "Arts 1",
        "Arts 2",
        "Engineering",
        "Health",
        "Environment",
        "Science 1",
        "Science 2",
        "Mathematics"
    };

    constexpr int COLUMNS = 4;
    constexpr int COLUMN_WIDTH = PANEL_WIDTH / COLUMNS;
    constexpr int ROW_HEIGHT = 32;
    constexpr int COLOUR_SIZE = 18;

    window.drawString(PANEL_X, LEGEND_Y, "MONOPOLY GROUPS", Xwindow::ForestGreen, 16);

    for (int i = 0; i < 8; ++i) {
        int row = i / COLUMNS;
        int col = i % COLUMNS;

        int x = PANEL_X + col * COLUMN_WIDTH;
        int y = LEGEND_Y + 15 + row * ROW_HEIGHT;

        int colour = getMonopolyColour(groupNames[i]);
        // Border around colour indicator
        window.fillRectangle(x, y, COLOUR_SIZE, COLOUR_SIZE, Xwindow::Black);
        // Colour indicator
        window.fillRectangle(x + 1, y + 1, COLOUR_SIZE - 2, COLOUR_SIZE - 2, colour);

        // Monopoly group name
        window.drawString(x + COLOUR_SIZE + 7, y + 14, displayNames[i]);
    }
}

void GraphicsDisplay::drawMessages() {
    constexpr int MAX_LINES = 7;
    constexpr int MAX_CHARS = 130;
    constexpr int HEADER_HEIGHT = 28;
    constexpr int LINE_HEIGHT = 17;

    window.fillRectangle(MARGIN, MESSAGE_Y, BOARD_WIDTH, MESSAGE_HEIGHT, Xwindow::ForestGreen);
    window.fillRectangle(MARGIN + 1, MESSAGE_Y + 1, BOARD_WIDTH - 2, MESSAGE_HEIGHT - 2, Xwindow::TileCream);
    window.fillRectangle(MARGIN, MESSAGE_Y, BOARD_WIDTH, HEADER_HEIGHT, Xwindow::ForestGreen);
    window.drawString(MARGIN + 12, MESSAGE_Y + 20, "GAME ACTIVITY", Xwindow::White, 16);

    const auto &messages = game.getMessages();

    int start = 0;

    if (static_cast<int>(messages.size()) > MAX_LINES) {
        start = messages.size() - MAX_LINES;
    }

    int y = MESSAGE_Y + HEADER_HEIGHT + 16;

    for (int i = start; i < static_cast<int>(messages.size()); ++i) {
        window.drawString(MARGIN + 12, y, messages[i].substr(0, MAX_CHARS), Xwindow::Charcoal, 12);
        y += LINE_HEIGHT;
    }
}

void GraphicsDisplay::render() {
    clearCanvas();

    const Board &board = game.getBoard();

    for (int i = 0; i < board.getSize(); ++i) {
        drawSquare(board.getSquare(i));
    }

    drawLogo();
    drawCurrentTurn();
    drawMonopolyLegend();
    drawPlayers();
    drawMessages();
    window.flush();
}

void GraphicsDisplay::notify() {
    render();
}



