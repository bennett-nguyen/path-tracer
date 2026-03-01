#ifndef IMAGE_LOADER_HPP
#define IMAGE_LOADER_HPP

#define STBI_FAILURE_USERMSG
#include <cstdint>
#include <fstream>

#include "stb_image.h"

class Image {
    const int byte_per_pixels = 3;
    float*   fdata = nullptr;
    uint8_t* bdata = nullptr;
    int image_width  {};
    int image_height {};
    int num_channels {};

public:
    Image() = default;
    ~Image();

    explicit Image(const std::string& filename);

    bool load(const std::string& filename);
};

#endif