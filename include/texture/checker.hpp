#ifndef CHECKER_HPP
#define CHECKER_HPP

#include "utility.hpp"
#include "solid_color.hpp"

class CheckerTexture : public Texture {
    double inv_scale {};
    shared_ptr<SolidColorTexture> even {};
    shared_ptr<SolidColorTexture> odd {};

public:
    CheckerTexture(double scale, const Color3& even_color, const Color3& odd_color);
    CheckerTexture(double scale, const shared_ptr<SolidColorTexture>& even, const shared_ptr<SolidColorTexture>& odd);

    [[nodiscard]] Color3 value(double u, double v, const Point3& p) const override;
};

#endif