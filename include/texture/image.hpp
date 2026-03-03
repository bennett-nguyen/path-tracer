#ifndef RTX_IMAGE_HPP
#define RTX_IMAGE_HPP

#include "image_loader.hpp"
#include "texture.hpp"

class ImageTexture : public Texture {
    Image image {};

public:
    explicit ImageTexture(const std::string& filename) : image(filename) {}

    Color3 value(double u, double v, const Point3& p) const override;
};

#endif