#ifndef LAMBERT_HPP
#define LAMBERT_HPP

#include "color3.hpp"
#include "material.hpp"
#include "checker.hpp"

class Lambertian final : public Material {
    shared_ptr<Texture> texture {};

public:
    explicit Lambertian(const Color3& albedo) : texture(make_shared<SolidColorTexture>(albedo)) {};
    explicit Lambertian(const shared_ptr<Texture>& texture) : texture(texture) {}

    bool scatter(const Ray& ray_in, const HitRecord& record, Color3& attenuation, Ray& scattered) const override;
};

#endif