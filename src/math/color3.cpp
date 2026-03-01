#include "color3.hpp"

double linearToGamma(const double linear_component) {
    if (linear_component <= 0.0) return 0.0;
    return std::sqrt(linear_component);
}

void printColor(std::ofstream &out_file, const Color3 &c) {
    static const Interval INTENSITY(0.000, 0.999);

    const double r = linearToGamma(c.x());
    const double g = linearToGamma(c.y());
    const double b = linearToGamma(c.z());

    const int translated_r = static_cast<int>(256 * INTENSITY.clamp(r));
    const int translated_g = static_cast<int>(256 * INTENSITY.clamp(g));
    const int translated_b = static_cast<int>(256 * INTENSITY.clamp(b));

    out_file << translated_r << ' ' << translated_g << ' ' << translated_b << '\n';
}
