#include "ray.hpp"

Point3& Ray::origin() { return origin_; }
const Point3& Ray::origin() const { return origin_; }

Vector3& Ray::direction() { return direction_; }
const Vector3& Ray::direction() const { return direction_; }

const double& Ray::time() const { return time_; }

Point3 Ray::at(const double t) const {
    return origin() + t * direction();
}