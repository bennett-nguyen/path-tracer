#ifndef IMAGE_LOADER_HPP
#define IMAGE_LOADER_HPP

#include <cstdint>
#include <iostream>
#include <fstream>

#define STBI_FAILURE_USERMSG
#include "stb_image.h"

class Image {
    int bytes_per_scanline {};
    const int byte_per_pixels = 3;
    float*   fdata = nullptr;
    uint8_t* bdata = nullptr;
    int width_  {};
    int height_ {};

    static int clamp(int x, int low, int high);
    static uint8_t floatToByte(float value);
    void convertFloatPixelDataToBytes();

public:
    Image() = default;
    explicit Image(const std::string& filename);
    ~Image();

    int width() const;
    int height() const;

    bool load(const std::string& filename);

    const uint8_t* getPixelData(int x, int y) const;
};

#endif