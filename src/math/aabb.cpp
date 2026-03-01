#include "aabb.hpp"

const AABB AABB::EMPTY = { Interval::EMPTY, Interval::EMPTY, Interval::EMPTY };
const AABB AABB::UNIVERSE = { Interval::UNIVERSE, Interval::UNIVERSE, Interval::UNIVERSE };

AABB::AABB(const AABB &aabb1, const AABB &aabb2) {
    x() = { aabb1.x(), aabb2.x() };
    y() = { aabb1.y(), aabb2.y() };
    z() = { aabb1.z(), aabb2.z() };
}

AABB::AABB(const Point3 &a, const Point3 &b) {
    x() = (a.x() <= b.x()) ? Interval(a.x(), b.x()) : Interval(b.x(), a.x());
    y() = (a.y() <= b.y()) ? Interval(a.y(), b.y()) : Interval(b.y(), a.y());
    z() = (a.z() <= b.z()) ? Interval(a.z(), b.z()) : Interval(b.z(), a.z());
}

bool AABB::hit(const Ray &ray, Interval ray_interval) const {
    Point3 ray_origin = ray.origin();
    Vector3 ray_direction = ray.direction();

    for (int axis_idx = 0; axis_idx < 3; axis_idx++) {
        const Interval& axis = axisInterval(axis_idx);
        const double inv_direction = 1.0 / ray_direction[axis_idx];

        const double t0 = (axis.min() - ray_origin[axis_idx]) * inv_direction;
        const double t1 = (axis.max() - ray_origin[axis_idx]) * inv_direction;

        if (t0 < t1) {
            if (t0 > ray_interval.min()) ray_interval.min() = t0;
            if (t1 < ray_interval.max()) ray_interval.max() = t1;
        } else {
            if (t1 > ray_interval.min()) ray_interval.min() = t1;
            if (t0 < ray_interval.max()) ray_interval.max() = t0;
        }

        if (ray_interval.max() <= ray_interval.min()) return false;
    }

    return true;
}

const Interval &AABB::axisInterval(const int index) const {
    if (index == 1) return y();
    if (index == 2) return z();
    return x();
}

int AABB::longestAxis() const {
    if (x().size() > y().size()) {
        return (x().size() > z().size()) ? 0 : 2;
    }

    return (y().size() > z().size()) ? 1 : 2;
}
