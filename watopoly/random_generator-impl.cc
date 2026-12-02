module RandomGenerator;

import <chrono>;

RandomGenerator::RandomGenerator() {
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    rng = default_random_engine{seed};
} 
RandomGenerator::RandomGenerator(unisgned seed) : rng{seed} {}

int RandomGenerator::randomInt(int low, int high) {
    int range = high - low + 1;
    int i = rng() % range;
    return low + i;
}
