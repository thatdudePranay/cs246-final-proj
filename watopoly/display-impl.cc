module Display;

import <iostream>;

using namespace std;

Display::Display(const Game &game) : game{game} {}

void Display::notify() {
    render();
}

void Display::render() const {
    //to do
    // get the board squares and their states
    // the building states
    //player positons etc
    //print shi

    cout << "Board updated" << endl;
}
