#include "metal.hpp"

bool Metal::scatter(const Ray &ray_in, const HitRecord &record, Color3 &attenuation, Ray &scattered) const {
    Vector3 reflected_direction = reflect(ray_in.direction(), record.surface_normal);
    reflected_direction = unit(reflected_direction) + fuzz * randomUnitVector();
    scattered = { record.where, reflected_direction, ray_in.time() };
    attenuation = albedo;
    return dot(reflected_direction, record.surface_normal) > 0.0;
}
