#include "interval.hpp"

const Interval Interval::EMPTY {};
const Interval Interval::UNIVERSE { -RTX_INFINITY, RTX_INFINITY };

Interval::Interval(const Interval& a, const Interval& b) {
    min() = std::fmin(a.min(), b.min());
    max() = std::fmax(a.max(), b.max());
}

double& Interval::min() { return min_; }
const double& Interval::min() const { return min_; }

double& Interval::max() { return max_; }
const double& Interval::max() const { return max_; }

double Interval::size() const {
    return max() - min();
}

bool Interval::contains(const double x) const {
    return min() <= x && x <= max();
}

bool Interval::surrounds(const double x) const {
    return min() < x && x < max();
}

double Interval::clamp(const double x) const {
    if (x < min()) return min();
    if (x > max()) return max();
    return x;
}

Interval Interval::expand(const double delta) const {
    const double padding = delta * 0.5;
    return { min() - padding, max() + padding };
}
