#include "dielectric.hpp"

double Dielectric::reflectance(const double cosine, const double refraction_index) {
    // Use Schlick's approximation for reflectance.
    auto r0 = (1 - refraction_index) / (1 + refraction_index);
    r0 = r0*r0;
    return r0 + (1-r0)*std::pow((1 - cosine),5);
}

bool Dielectric::scatter(const Ray &ray_in, const HitRecord &record, Color3 &attenuation, Ray &scattered) const {
    attenuation = { 1.0, 1.0, 1.0 };
    const double REFRACTION_RATIO = record.is_front_face ? (1.0 / refraction_index) : refraction_index;

    const Vector3 UNIT_INCIDENT = unit(ray_in.direction());
    const double COS_THETA_INCIDENT = std::fmin(dot(-UNIT_INCIDENT, record.surface_normal), 1.0);
    const double COS_THETA_REFRACTED_SQUARED = 1.0 - (REFRACTION_RATIO * REFRACTION_RATIO) * (1.0 - COS_THETA_INCIDENT * COS_THETA_INCIDENT);

    Vector3 direction {};

    if (COS_THETA_REFRACTED_SQUARED < 0.0 or reflectance(COS_THETA_INCIDENT, REFRACTION_RATIO) > randomDouble()) {
        direction = reflect(UNIT_INCIDENT, record.surface_normal);
    } else {
        direction = REFRACTION_RATIO * UNIT_INCIDENT + record.surface_normal * (REFRACTION_RATIO * COS_THETA_INCIDENT - std::sqrt(COS_THETA_REFRACTED_SQUARED));
    }

    scattered = { record.where, direction, ray_in.time() };
    return true;
}