#include "../../include/base/hittable.hpp"

void HitRecord::setFaceNormal(const Ray &ray, const Vector3 &outward_normal) {
    is_front_face = dot(ray.direction(), outward_normal) < 0.0;
    surface_normal = is_front_face ? outward_normal : -outward_normal;
}
