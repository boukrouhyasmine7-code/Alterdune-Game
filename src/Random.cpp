#include "Random.h"
#include <random>
#include <chrono>

namespace {
    // One engine for the whole program, seeded once.
    std::mt19937& engine() {
        static std::mt19937 eng(
            static_cast<unsigned>(
                std::chrono::high_resolution_clock::now().time_since_epoch().count()
            )
        );
        return eng;
    }
}

int Random::range(int min, int max) {
    if (max < min) std::swap(min, max);
    std::uniform_int_distribution<int> dist(min, max);
    return dist(engine());
}
