#ifndef INTERVAL_HPP
#define INTERVAL_HPP

#include "utility.hpp"

class Interval {
    double min_ {};
    double max_ {};

public:
    Interval() : min_(+RTX_INFINITY), max_(-RTX_INFINITY) {}

    Interval(const Interval& a, const Interval& b);
    Interval(const double min, const double max) : min_(min), max_(max) {}

    double& min();
    [[nodiscard]] const double& min() const;

    double& max();
    [[nodiscard]] const double& max() const;

    [[nodiscard]] double size() const;
    [[nodiscard]] bool contains(double x) const;
    [[nodiscard]] bool surrounds(double x) const;

    [[nodiscard]] double clamp(double x) const;
    [[nodiscard]] Interval expand(double delta) const;

    static const Interval EMPTY, UNIVERSE;
};

#endif