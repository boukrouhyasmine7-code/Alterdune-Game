#ifndef RANDOM_H
#define RANDOM_H

// Centralized RNG using <random>, as required by the spec.
// A single seeded mt19937 instance is shared by the whole program,
// so each draw is independent (no per-call reseeding).
class Random {
public:
    // Returns a random integer in the inclusive range [min, max].
    static int range(int min, int max);
};

#endif // RANDOM_H
