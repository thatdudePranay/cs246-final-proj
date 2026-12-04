export module CommandInterpreter;

import Game;
import Player;
import <iostream>;
import <sstream>;
import <string>;

using namespace std;


export class CommandInterpreter {
  Game &game;
  istream &in;
  bool testing; // used to allow/probihit users from using roll(die1, die2) cmd

  bool readReply(string &line);
  void showTurnPrompt();
  void interpret(const string &line);
  void handleTrade(istringstream &args);
  void printAssets(const Player &player);

  public:
    CommandInterpreter(Game &game, istream &in, bool testing);
    void run();   
};
