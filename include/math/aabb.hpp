#ifndef AABB_HPP
#define AABB_HPP

#include "ray.hpp"
#include "interval.hpp"

class AABB {
    Interval x_ {}, y_ {}, z_ {};

public:
    AABB() = default;
    AABB(const AABB& aabb1, const AABB& aabb2);

    AABB(const Interval &x, const Interval &y, const Interval &z) :
        x_(x), y_(y), z_(z) {}

    AABB(const Point3& a, const Point3& b);

    Interval& x() { return x_; }
    [[nodiscard]] const Interval& x() const { return x_; }

    Interval& y() { return y_; }
    [[nodiscard]] const Interval& y() const { return y_; }

    Interval& z() { return z_; }
    [[nodiscard]] const Interval& z() const { return z_; }

    bool hit(const Ray& ray, Interval ray_interval) const;
    [[nodiscard]] const Interval& axisInterval(int index) const;

    int longestAxis() const;

    static const AABB EMPTY, UNIVERSE;
};

#endif