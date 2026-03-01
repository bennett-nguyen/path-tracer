#ifndef SOLID_COLOR_HPP
#define SOLID_COLOR_HPP

#include "texture.hpp"

class SolidColorTexture : public Texture {
    Color3 albedo {};

public:
    explicit SolidColorTexture(const Color3& albedo) : albedo(albedo) {}
    SolidColorTexture(const double red, const double green, const double blue) : albedo(Color3(red, green, blue)) {}

    [[nodiscard]] Color3 value(const double u, const double v, const Point3& p) const override {
        return albedo;
    }
};

#endif