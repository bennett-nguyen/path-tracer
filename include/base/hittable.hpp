#ifndef HITTABLE_HPP
#define HITTABLE_HPP

#include "aabb.hpp"
#include "interval.hpp"

class Material;

class HitRecord {
public:
    double t {};
    double u {};
    double v {};
    Point3 where {};
    bool is_front_face {};
    Vector3 surface_normal {};

    shared_ptr<Material> material {};

    void setFaceNormal(const Ray& ray, const Vector3& outward_normal);
};

class Hittable {
public:
    virtual ~Hittable() = default;
    virtual bool hit(const Ray& ray, const Interval& interval, HitRecord& record) const = 0;
    virtual AABB& boundingBox() = 0;
    [[nodiscard]] virtual const AABB& boundingBox() const = 0;
};

#endif