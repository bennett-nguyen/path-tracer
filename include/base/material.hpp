#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include "hittable.hpp"
#include "color3.hpp"

class Material {
public:
    virtual ~Material() = default;

    virtual bool scatter(const Ray& ray_in, const HitRecord& record, Color3& attenuation, Ray& scattered) const;
};

#endif
