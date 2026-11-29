module Board;

using namespace std;

Board::Board() {
    // vector cap for 40 elements
    squares.reserve(40);

    // so here we'd instantiate all 40 squares
    // the ownable and unownable types
    // ideally in position order

    // something like this:
    // squares.push_back(make_unique<CollectOsap>(/* args */));
    // squares.push_back(make_unique<AcademicBuilding>(/* args */));
    // squares.push_back(make_unique<SLC>(/* args */));
}

Square &Board::getSquare(int position) {
    return *squares.at(position);
}

const Square &Board::getSquare(int position) const {
    return *squares.at(position);
}

int Board::getSize() const {
    return squares.size();
}
