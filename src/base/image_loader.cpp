#include "image_loader.hpp"

Image::Image(const std::string &filename) {
    if (load(filename)) {
        return;
    }

    std::cerr << "CAN'T LOAD IMAGE " << filename << "!\n";
}

bool Image::load(const std::string &filename) {
    int num_channels {};
    fdata = stbi_loadf(filename.c_str(), &width_, &height_, &num_channels, byte_per_pixels);
    if (fdata == nullptr) return false;

    bytes_per_scanline = width() * byte_per_pixels;
    convertFloatPixelDataToBytes();
    return true;
}

const uint8_t* Image::getPixelData(int x, int y) const {
    static uint8_t magenta[] = { 255, 0, 255 };
    if (bdata == nullptr) return magenta;

    x = clamp(x, 0, width());
    y = clamp(y, 0, height());

    return bdata + y * bytes_per_scanline + x * byte_per_pixels;
}

Image::~Image() {
    delete[] bdata;
    free(fdata);
}

int Image::clamp(const int x, const int low, const int high) {
    if (x < low) return low;
    if (x >= high) return high - 1;
    return x;
}

uint8_t Image::floatToByte(const float value) {
    if (value <= 0.0) {
        return 0;
    }

    if (1.0 <= value) {
        return 255;
    }

    return static_cast<uint8_t>(256.0f * value);
}

void Image::convertFloatPixelDataToBytes() {
    int total_bytes = width() * height() * byte_per_pixels;
    bdata = new uint8_t[total_bytes];

    auto* bptr = bdata;
    auto* fptr = fdata;

    for (int i = 0; i < total_bytes; i++, bptr++, fptr++) {
        *bptr = floatToByte(*fptr);
    }
}

int Image::width() const {
    if (fdata == nullptr) return 0;

    return width_;
}

int Image::height() const {
    if (fdata == nullptr) return 0;

    return height_;
}
