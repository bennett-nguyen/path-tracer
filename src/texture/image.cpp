#include "image.hpp"

Color3 ImageTexture::value(double u, double v, const Point3 &p) const {
    if (image.height() <= 0) return { 0, 1.0, 1.0 };

    u = Interval(0, 1).clamp(u);
    v = 1.0 - Interval(0, 1).clamp(v);

    auto i = static_cast<int>(u * image.width());
    auto j = static_cast<int>(v * image.height());
    auto pixel = image.getPixelData(i, j);
    constexpr double color_scale = 1.0 / 255.0;

    return { color_scale * pixel[0], color_scale * pixel[1], color_scale * pixel[2] };
}
