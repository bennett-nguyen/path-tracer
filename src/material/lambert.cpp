#include "lambert.hpp"

constexpr double LAMBERTIAN_SCATTER_PROBABILITY = 1.0;
constexpr double LAMBERTIAN_ALBEDO_SCATTER_BOOST = 1.0 / LAMBERTIAN_SCATTER_PROBABILITY;

bool Lambertian::scatter(const Ray &ray_in, const HitRecord &record, Color3 &attenuation, Ray &scattered) const {
    const bool SHOULD_SCATTER = bernoulliDistribution(LAMBERTIAN_SCATTER_PROBABILITY);
    if (not SHOULD_SCATTER) return false;
    Vector3 scatter_direction = record.surface_normal + randomUnitVector();

    if (scatter_direction.nearZero()) {
        scatter_direction = record.surface_normal;
    }

    scattered = { record.where, scatter_direction, ray_in.time() };
    attenuation = LAMBERTIAN_ALBEDO_SCATTER_BOOST * texture->value(record.u, record.v, record.where);
    return true;
}