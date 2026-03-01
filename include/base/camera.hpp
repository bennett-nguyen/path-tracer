#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "hittable.hpp"
#include "material.hpp"
#include "color3.hpp"

enum ImageResolution {
    SD360 = 640,
    SD = 854,
    HD = 1280,
    FULL_HD = 1920,
    HD_2K = 2560,
    UHD_4K = 3840,
    UHD_8K = 7680
};

class Camera {
    int image_height {};
    double pixel_samples_scale {};
    Point3 center {};
    Point3 pixel_00 {};
    Vector3 delta_u {};
    Vector3 delta_v {};

    Vector3 u {}, v {}, w {};
    Vector3 defocus_disk_u {};
    Vector3 defocus_disk_v {};

    void initialize();
    static Color3 determineRayColor(const Ray& ray, const Hittable& world, const int depth);
    Ray getRay(const int image_row, const int image_column) const;
    static Vector3 sampleSquare();
    Point3 defocusDiskSample() const;

public:
    int image_width = SD360;
    int samples_per_pixel = 1;
    int max_depth = 10;
    double v_fov = 90;
    double aspect_ratio = 16.0 / 9.0;

    double defocus_angle = 10;
    double focus_distance = 3.4;

    Point3 look_from = { 0, 0, 0 };
    Point3 look_at = { 0, 0, -1 };
    Vector3 vup = { 0, 1, 0 };

    void render(const Hittable& world);
};

#endif