// export module RandomGenerator;

// import <random>;

// using namespace std;

// export class RandomGenerator {
//     default_random_engine rng;

//   public:
//     RandomGenerator();
//     RandomGenerator(unsigned seed);

//     ~RandomGenerator() noexcept;

//     int randomInt(int low, int high);

// };

export module RandomGenerator;

export class RandomGenerator {
public:
    RandomGenerator();
    RandomGenerator(unsigned seed);
    int rollDie();
    ~RandomGenerator() noexcept;
    int randomInt(int low, int high);
};
