module Subject;

import <algorithm>;

using namespace std;

void Subject::attach(Observer *o) {
    observers.push_back(o);
}

void Subject::detach(Observer *o) {
    observers.erase(
        remove(observers.begin(), observers.end(), o),
        observers.end();
    );
}

void Subject::notifyObservers() {
    for(auto o : observers) {
        o->notify();
    }
}
