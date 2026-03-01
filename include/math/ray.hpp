#ifndef RAY_HPP
#define RAY_HPP

#include "vec3.hpp"

class Ray {
    Point3 origin_ {};
    Vector3 direction_ {};
    double time_ {};

public:
    Ray() = default;
    Ray(const Point3 &origin, const Vector3 &direction) : origin_ {origin}, direction_ {direction} {};
    Ray(const Point3 &origin, const Vector3 &direction, const double time) : origin_ {origin}, direction_ {direction}, time_(time) {};

    Point3& origin();
    [[nodiscard]] const Point3& origin() const;

    Vector3& direction();
    [[nodiscard]] const Vector3& direction() const;

    [[nodiscard]] const double& time() const;

    [[nodiscard]] Point3 at(double t) const;
};

#endif