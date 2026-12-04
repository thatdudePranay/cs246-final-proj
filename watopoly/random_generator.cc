export module RandomGenerator;

import <random>;
import <chrono>;

export class RandomGenerator {
    std::default_random_engine rng;

public:
    RandomGenerator(): rng{static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count())} {}

    RandomGenerator(unsigned seed): rng{seed} {}

    ~RandomGenerator() noexcept = default;

    int randomInt(int low, int high) {
        int range = high - low + 1;
        return low + rng() % range;
    }
};
