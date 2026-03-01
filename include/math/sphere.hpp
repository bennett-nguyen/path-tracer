#ifndef SPHERE_HPP
#define SPHERE_HPP

#include "ray.hpp"
#include "aabb.hpp"
#include "interval.hpp"
#include "hittable.hpp"

class Sphere final : public Hittable {
    Ray center {};
    double radius {};
    shared_ptr<Material> material {};
    AABB bounding_box {};

public:
    Sphere(const Point3& static_center, double radius, const shared_ptr<Material> &material);
    Sphere(const Point3& center1, const Point3& center2, double radius, const shared_ptr<Material> &material);

    [[nodiscard]] const AABB& boundingBox() const override;
    AABB& boundingBox() override;
    bool hit(const Ray& ray, const Interval& interval, HitRecord& record) const override;
    static void getSphereUVs(double &u, double &v, const Point3& p);
};

#endif