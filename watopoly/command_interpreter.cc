export module CommandInterpreter;

import Game;
import <iostream>;
import <sstream>;
import <string>;

using namespace std;


export class CommandInterpreter {

    Game &game;
    istream &in;
    ostream &out;
    bool testing; // used to allow/probihit users from using roll(die1, die2) cmd

    void interpret(const string &line);

  public:
    CommandInterpreter(Game &game, istream &in, ostream &out, bool testing);
    void run();   
};
