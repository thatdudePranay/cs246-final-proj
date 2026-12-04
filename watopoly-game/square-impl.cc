module Square;

using namespace std;

Square::Square(const string &name, int position) : name{name}, position{position} {}

string Square::getName() const {
    return name;
}

int Square::getPosition() const {
    return position;
}


bool Square::isOwnable() const { return false; }
Player *Square::getOwner() const { return nullptr; }
void Square::setOwner(Player *owner) {}
bool Square::isMortgaged() const { return false; }
void Square::setMortgaged(bool status) {}
int Square::getImprovements() const { return 0; }
void Square::buildImprovement() {}
