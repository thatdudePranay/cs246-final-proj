export module RandomGenerator;

import <random>;

using namespace std;

export struct DiceRoll {
    int die1;
    int die2;
};

export class RandomGenerator {
    default_random_engine rng;

    public:
    
    
    RandomGenerator();
    RandomGenerator(unisgned seed);
    int randomInt(int low, int high);

    DiceRoll rollDice();

};