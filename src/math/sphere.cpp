#include "sphere.hpp"

Sphere::Sphere(const Point3 &static_center, const double radius, const shared_ptr<Material> &material)
    : center(static_center, { 0, 0, 0 }), radius(std::fmax(0.0, radius)), material(material) {
    const Vector3 r_vec { radius };
    boundingBox() = { static_center - r_vec, static_center + r_vec };
}

Sphere::Sphere(const Point3 &center1, const Point3 &center2, double radius, const shared_ptr<Material> &material)
    : center(center1, center2 - center1), radius(std::fmax(0.0, radius)), material(material) {
    const Vector3 r_vec { radius };
    const AABB bbox1 = { center.at(0) - r_vec, center.at(0) + r_vec };
    const AABB bbox2 = { center.at(1) - r_vec, center.at(1) + r_vec };
    boundingBox() = { bbox1, bbox2 };
}

[[nodiscard]] const AABB& Sphere::boundingBox() const {
    return bounding_box;
}

AABB& Sphere::boundingBox() {
    return bounding_box;
}

void Sphere::getSphereUVs(double &u, double &v, const Point3 &p) {
    const double theta = std::acos(-p.y());
    const double phi = std::atan2(-p.z(), p.x()) + M_PI;

    u = phi / (2.0 * M_PI);
    v = theta / M_PI;
}

bool Sphere::hit(const Ray &ray, const Interval &interval, HitRecord &record) const {
    const Vector3 ray_direction = ray.direction();
    const Point3 ray_origin = ray.origin();

    Point3 current_center = center.at(ray.time());
    const Vector3 co = current_center - ray_origin;

    const double a = ray_direction.lengthSquared();
    const double h = dot(ray_direction, co);
    const double c = co.lengthSquared() - radius * radius;

    const double delta_prime = h * h - a * c;

    if (delta_prime < 0.0) {
        return false;
    }

    double t = (h - std::sqrt(delta_prime)) / a;
    if (t <= interval.min() || t >= interval.max()) {
        t = (h + std::sqrt(delta_prime)) / a;

        if (t <= interval.min() || t >= interval.max()) {
            return false;
        }
    }

    record.where = ray.at(t);
    record.t = t;
    const Vector3 outward_normal = (record.where - current_center) / radius;
    record.setFaceNormal(ray, outward_normal);
    record.material = material;
    getSphereUVs(record.u, record.v, outward_normal);

    return true;
}
