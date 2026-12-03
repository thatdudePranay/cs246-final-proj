// module RandomGenerator;

// //import <chrono>;
// import <random>;

// using namespace std;

// // RandomGenerator::RandomGenerator() : rng{static_cast<unsigned>(chrono::system_clock::now().time_since_epoch().count())} {}
// RandomGenerator::RandomGenerator() : rng{42} {}
// RandomGenerator::RandomGenerator(unsigned seed) : rng{seed} {}

// RandomGenerator::~RandomGenerator() noexcept = default;

// int RandomGenerator::randomInt(int low, int high) {
//     int range = high - low + 1;
//     int i = rng() % range;
//     return low + i;
// }

module RandomGenerator;

RandomGenerator::RandomGenerator() {}

RandomGenerator::RandomGenerator(unsigned seed) {}

RandomGenerator::~RandomGenerator() noexcept = default;

int RandomGenerator::randomInt(int low, int high) {
    return low;
}

int RandomGenerator::rollDie() {
    return randomInt(1, 6);
}
