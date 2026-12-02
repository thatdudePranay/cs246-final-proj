module RandomGenerator;

import <chrono>;
import <random>;

using namespace std;

RandomGenerator::RandomGenerator() {
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    rng = default_random_engine{seed};
} 
RandomGenerator::RandomGenerator(unsigned seed) : rng{seed} {}

int RandomGenerator::randomInt(int low, int high) {
    int range = high - low + 1;
    int i = rng() % range;
    return low + i;
}

int RandomGenerator::rollDie() {
    return randomInt(1, 6);
}
