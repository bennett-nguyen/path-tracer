#ifndef DIELECTRIC_HPP
#define DIELECTRIC_HPP

#include "color3.hpp"
#include "material.hpp"

class Dielectric final : public Material {
    double refraction_index {};

    static double reflectance(double cosine, double refraction_index);

public:
    explicit Dielectric(const double refraction_index) : refraction_index(refraction_index) {}
    bool scatter(const Ray& ray_in, const HitRecord& record, Color3& attenuation, Ray& scattered) const override;
};

#endif