#include "checker.hpp"

CheckerTexture::CheckerTexture(const double scale, const Color3 &even_color, const Color3 &odd_color)
    : inv_scale(1.0 / scale), even(make_shared<SolidColorTexture>(even_color)), odd(make_shared<SolidColorTexture>(odd_color)) {}

CheckerTexture::CheckerTexture(const double scale, const shared_ptr<SolidColorTexture> &even, const shared_ptr<SolidColorTexture> &odd)
    : inv_scale(1.0 / scale), even(even), odd(odd) {}

Color3 CheckerTexture::value(const double u, const double v, const Point3 &p) const {
    const int x_int = std::floor(inv_scale * p.x());
    const int y_int = std::floor(inv_scale * p.y());
    const int z_int = std::floor(inv_scale * p.z());

    const bool is_even = ((x_int + y_int + z_int) % 2 == 0);

    if (is_even) return even->value(u, v, p);
    return odd->value(u, v, p);
}
