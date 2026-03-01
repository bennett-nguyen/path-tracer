#ifndef UTILITY_HPP
#define UTILITY_HPP

#include <memory>
#include <random>

using std::make_shared;
using std::shared_ptr;

constexpr double RTX_INFINITY = std::numeric_limits<double>::infinity();

inline double degToRads(const double degrees) {
    return degrees * M_PI / 180.0;
}

inline int randomInt(const int min, const int max) {
    thread_local std::mt19937 rng(std::random_device{}());
    static std::uniform_int_distribution<std::mt19937::result_type> dist(min,max);
    return dist(rng);
}

inline double randomDouble() {
    static std::uniform_real_distribution<double> distribution(0.0, 1.0);
    thread_local std::mt19937 gen(std::random_device{}());
    return distribution(gen);
}

inline double randomDouble(const double min, const double max) {
    return min + (max - min) * randomDouble();
}

inline bool bernoulliDistribution(const double p) {
    thread_local std::mt19937 gen(std::random_device{}());
    static std::bernoulli_distribution dist(p);
    return dist(gen);
}

#endif