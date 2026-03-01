#ifndef METAL_HPP
#define METAL_HPP

#include "color3.hpp"
#include "material.hpp"

class Metal final : public Material {
    Color3 albedo {};
    double fuzz {};

public:
    explicit Metal(const Color3& albedo, const double fuzz)
        : albedo(albedo), fuzz(std::fmin(std::fmax(fuzz, 0.0), 1.0)) {};

    bool scatter(const Ray& ray_in, const HitRecord& record, Color3& attenuation, Ray& scattered) const override;
};

#endif