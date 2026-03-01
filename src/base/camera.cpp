#include "camera.hpp"

void Camera::initialize()  {
    pixel_samples_scale = 1.0 / samples_per_pixel;
    image_height = std::max(static_cast<int>(image_width / aspect_ratio), 1);

    const double THETA = degToRads(v_fov);
    const double VIEWPORT_HEIGHT = 2 * std::tan(THETA * 0.5) * focus_distance;
    const double VIEWPORT_WIDTH = VIEWPORT_HEIGHT * static_cast<double>(image_width) / image_height;

    center = look_from;

    w = unit(look_from - look_at);
    u = unit(cross(vup, w));
    v = cross(w, u);

    const Vector3 VIEWPORT_U = VIEWPORT_WIDTH * u;
    const Vector3 VIEWPORT_V = VIEWPORT_HEIGHT * -v;
    delta_u = VIEWPORT_U / image_width;
    delta_v = VIEWPORT_V / image_height;

    const Point3 VIEWPORT_UPPER_LEFT = center - focus_distance * w - VIEWPORT_U / 2 - VIEWPORT_V / 2;
    pixel_00 = VIEWPORT_UPPER_LEFT + 0.5 * (delta_u + delta_v);

    auto defocus_radius = focus_distance * std::tan(degToRads(defocus_angle * 0.5));
    defocus_disk_u = u * defocus_radius;
    defocus_disk_v = v * defocus_radius;
}

void Camera::render(const Hittable &world) {
    initialize();

    std::ofstream out_file("./image.ppm");
    out_file << "P3\n" << image_width << " " << image_height << "\n255\n";

    for (int j = 0; j < image_height; ++j) {
        std::clog << "\rProgress: " << j << '/' << image_height-1 << std::flush;

        for (int i = 0; i < image_width; ++i) {
            Color3 final_pixel_color { 0, 0, 0 };

            for (int sample = 0; sample < samples_per_pixel; sample++) {
                const Ray ray = getRay(i, j);
                final_pixel_color += determineRayColor(ray, world, max_depth);
            }

            final_pixel_color *= pixel_samples_scale;
            printColor(out_file, final_pixel_color);
        }
    }

    out_file.close();
}

Color3 Camera::determineRayColor(const Ray &ray, const Hittable &world, const int depth) {
    if (depth <= 0) return { 0, 0, 0 };
    HitRecord record {};

    if (world.hit(ray, { 0.001, RTX_INFINITY } , record)) {
        Ray scattered {};
        Color3 attenuation {};

        if (not record.material->scatter(ray, record, attenuation, scattered)) return { 0, 0, 0 };
        return attenuation * determineRayColor(scattered, world, depth-1);
    }

    Vector3 unit_direction = unit(ray.direction());
    const auto a = 0.5 * (unit_direction.y() + 1.0);
    return (1.0-a) * Color3(1.0, 1.0, 1.0) + a * Color3(0.5, 0.7, 1.0);
}

Ray Camera::getRay(const int image_row, const int image_column) const {
    Point3 offset = sampleSquare();
    const Point3 sampling_point = pixel_00 + (image_row + offset.x()) * delta_u + (image_column + offset.y()) * delta_v;
    Point3 ray_origin = (defocus_angle <= 0) ? center : defocusDiskSample();
    Vector3 ray_direction = sampling_point - ray_origin;

    double ray_time = randomDouble();
    return { ray_origin, ray_direction, ray_time };
}

Vector3 Camera::sampleSquare() {
    return { randomDouble() - 0.5, randomDouble() - 0.5, 0.0 };
}

Point3 Camera::defocusDiskSample() const {
    auto p = randomInUnitDisk();
    return center + p.x() * defocus_disk_u + p.y() * defocus_disk_v;
}


