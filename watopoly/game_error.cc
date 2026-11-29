export module GameError;

import <string>;

using namespace std;

export class GameError {
    string errorMessage;

    public:
        GameError(const string &message) : message{message} {}
        string what() const { 
            return errorMessage; 
        }
}