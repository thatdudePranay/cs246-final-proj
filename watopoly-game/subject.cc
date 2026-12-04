export module Subject;

import <vector>;
import Observer;

using namespace std;

export class Subject {
    vector<Observer*> observers;

  protected:
    void notifyObservers();
  public:
    void attach(Observer *o);
    void detach(Observer *o);
    virtual ~Subject() = default;
};
