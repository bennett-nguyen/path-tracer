#ifndef TEXTURE_HPP
#define TEXTURE_HPP

#include "color3.hpp"

class Texture {
public:
    virtual ~Texture() = default;
    [[nodiscard]] virtual Color3 value(double u, double v, const Point3& p) const = 0;
};

#endif
