module Display;

import Ownable;
import AcademicBuilding;
import Board;
import Player;

using namespace std;

namespace {
    const int TILE_WIDTH = 8;
    const int TILE_HEIGHT = 5;
    const int BOARD_SIDE = 11;
    constexpr int CANVAS_WIDTH = BOARD_SIDE * TILE_WIDTH + 1;
    constexpr int CANVAS_HEIGHT = BOARD_SIDE * TILE_HEIGHT + 1;
}

Display::Display(const Game &game) : game{game}, canvas {CANVAS_HEIGHT, string(CANVAS_WIDTH, ' ')} {}

void Display::clearCanvas() {
    for (auto &row : canvas) {
        row = string(CANVAS_WIDTH, ' ');
    }
}

void Display::writeText(int row, int col, const string &text) {
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        if (row >= 0 && row < CANVAS_HEIGHT && col + i >= 0 && col + i < CANVAS_WIDTH) {
            canvas[row][col+i] = text[i];
        }
    }
}

void Display::drawSquare(const Square &square) {
    int row;
    int col;

    getTileCoordinates(square.getPosition(), row, col);

    // horizontal borders
    for (int i = 0; i <= TILE_WIDTH; ++i) {
        canvas[row][col + i] = '-';
        canvas[row + TILE_HEIGHT][col + i] = '-';
    }
    // Draw vertical borders
    for (int i = 0; i <= TILE_HEIGHT; ++i) {
        canvas[row + i][col] = '|';
        canvas[row + i][col + TILE_WIDTH] = '|';
    }
    // Draw corners
    canvas[row][col] = '+';
    canvas[row][col + TILE_WIDTH] = '+';

    canvas[row + TILE_HEIGHT][col] = '+';
    canvas[row + TILE_HEIGHT][col + TILE_WIDTH] = '+';

    // draw square name across up to two rows
    string name = square.getName();
    if (name.size() <= TILE_WIDTH - 1) {
        writeText(row + 2, col + 1, name);
    } else {
        size_t split = name.rfind(' ', TILE_WIDTH - 1);

        if (split != string::npos) {
            writeText(row + 2, col + 1, name.substr(0, split));
            writeText(row + 3, col + 1, name.substr(split + 1, TILE_WIDTH - 1));
        } else {
            writeText(row + 2, col + 1, name.substr(0, TILE_WIDTH - 1));
            writeText(row + 3, col + 1, name.substr(TILE_WIDTH - 1, TILE_WIDTH - 1));
        }
    }

    // checkin if a square is ownable
    const Ownable *property = dynamic_cast<const Ownable*>(&square);
    if (property != nullptr && property->isMortgaged()) {
        writeText(row + 1, col + 1, "MORT");
        return;
    } 

    // check if square is academic building
    const AcademicBuilding *building = dynamic_cast<const AcademicBuilding*>(&square);
    if (building != nullptr) {
        string improvements(building->getImprovements(), 'I');
        writeText(row+1, col+1, improvements);
    }
}

void Display::drawPlayers() {
    for (const auto &playerPtr : game.getPlayers()) {
        const Player &player = *playerPtr;

        // Hide the player on board if they bankrupt
        if (player.getBankrupt()) {
            continue;
        }

        int row;
        int col;
        getTileCoordinates(player.getPosition(), row, col);
        int playerRow = row + TILE_HEIGHT - 1;

        for (int i = 1; i < TILE_WIDTH; ++i) {
            if (canvas[playerRow][col + i] == ' ') {
                canvas[playerRow][col + i] = player.getPiece();
                break;
            }
        }
    }
}

void Display::drawLogo() {
    const vector<string> logo = {
        "#   #    ##   #####   ###   ####    ###    #     #   #",
        "#   #   #  #    #    #   #  #   #  #   #   #      # # ",
        "# # #   ####    #    #   #  ####   #   #   #       #  ",
        "# # #   #  #    #    #   #  #      #   #   #       #  ",
        "#####   #  #    #     ###   #       ###    ####    #  "
    };

    int startRow = (CANVAS_HEIGHT - logo.size()) / 2;
    int startCol = (CANVAS_WIDTH - logo[0].size()) / 2;

    for (int i = 0; i < static_cast<int>(logo.size()); ++i) {
        writeText(startRow + i, startCol, logo[i]);
    }

    int logoWidth = logo[0].size();
    string border = "+" + string(logoWidth + 2, '-') + "+";
    writeText(startRow - 1, startCol - 2, border);
    writeText(startRow + logo.size(), startCol - 2, border);
    for (int i = 0; i < static_cast<int>(logo.size()); ++i) {
        writeText(startRow + i, startCol - 2, "|");
        writeText(startRow + i, startCol + logoWidth + 1, "|");
    }
}

void Display::drawMessages() const {
    const int MESSAGE_WIDTH = CANVAS_WIDTH - 2;
    const int MIN_MESSAGE_ROWS = 6;
    vector<string> lines;

    // Split long messages into smaller displayable lines
    for (const auto &message : game.getMessages()) {
        if (message.empty()) {
            lines.push_back("");
        }
        for (size_t i = 0; i < message.size(); i += MESSAGE_WIDTH) {
            lines.push_back(message.substr(i, MESSAGE_WIDTH));
        }
    }

    cout << '+' << string(MESSAGE_WIDTH, '-') << "+\n";
    string heading = "GAME OUTPUT";
    cout << '|' << heading << string(MESSAGE_WIDTH - heading.size(), ' ') << "|\n";
    cout << '+' << string(MESSAGE_WIDTH, '-') << "+\n";

    int rowsPrinted = 0;

    for (const auto &line : lines) {
        cout << '|' << line << string(MESSAGE_WIDTH - line.size(), ' ') << "|\n";
        ++rowsPrinted;
    }

    while (rowsPrinted < MIN_MESSAGE_ROWS) {
        cout << '|' << string(MESSAGE_WIDTH, ' ') << "|\n";
        ++rowsPrinted;
    }

    cout << '+' << string(MESSAGE_WIDTH, '-') << "+\n";
}

void Display::notify() {
    render();
}

void Display::render() {
    //to do
    // get the board squares and their states
    // the building states
    //player positons etc
    //print shi

    clearCanvas();
    const Board &board = game.getBoard();
    for(int i = 0; i < board.getSize(); ++i) {
        drawSquare(board.getSquare(i));
    }
    drawPlayers();
    drawLogo();

    // Some terminals move the erased screen into scrollback, so clear it afterward.
    cout << "\033[2J\033[3J\033[H";
    for (const auto &row : canvas) {
        cout << row << '\n';
    }

    drawMessages();

    cout << "> " << flush;
}

void Display::getTileCoordinates(int position, int &row, int &col) const {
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

    row *= TILE_HEIGHT;
    col *= TILE_WIDTH;
}


