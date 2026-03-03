#include "sphere.hpp"

#include "camera.hpp"
#include "bvh.hpp"
#include "hittable_list.hpp"

#include "lambert.hpp"
#include "metal.hpp"
#include "dielectric.hpp"

#include "checker.hpp"
#include "image.hpp"

void bouncingSphere() {
    HittableList world {};

    auto checker = make_shared<CheckerTexture>(0.6, Color3(.2, .3, .1), Color3(.9, .9, .9 ));
    auto ground_material = make_shared<Lambertian>(checker);
    world.add(make_shared<Sphere>(Point3(0,-1000,0), 1000, ground_material));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = randomDouble();
            Point3 center(a + 0.9*randomDouble(), 0.2, b + 0.9*randomDouble());

            if ((center - Point3(4, 0.2, 0)).length() > 0.9) {
                shared_ptr<Material> sphere_material;

                if (choose_mat < 0.8) {
                    // diffuse
                    auto albedo = Color3::random() * Color3::random();
                    sphere_material = make_shared<Lambertian>(albedo);
                    auto center2 = center + Vector3(0, randomDouble(0,.5), 0);
                    world.add(make_shared<Sphere>(center, center2, 0.2, sphere_material));
                } else if (choose_mat < 0.95) {
                    // metal
                    auto albedo = Color3::random(0.5, 1);
                    auto fuzz = randomDouble(0, 0.5);
                    sphere_material = make_shared<Metal>(albedo, fuzz);
                    world.add(make_shared<Sphere>(center, 0.2, sphere_material));
                } else {
                    // glass
                    sphere_material = make_shared<Dielectric>(1.5);
                    world.add(make_shared<Sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto earth_texture = make_shared<ImageTexture>("assets/textures/1kloc.png");
    auto material3 = make_shared<Lambertian>(earth_texture);

    world.add(make_shared<Sphere>(Point3(4, 1, 0), 1.0, material3));

    world = HittableList(make_shared<BVH_Node>(world));
    Camera camera {};

    camera.aspect_ratio      = 16.0 / 9.0;
    camera.image_width       = ImageResolution::UHD_8K;
    camera.samples_per_pixel = 500;
    camera.max_depth         = 50;

    camera.v_fov     = 20;
    camera.look_from = { 4,1.5,7 };
    camera.look_at   = { 4,1,0 };
    camera.vup      = { 0,1,0 };

    camera.defocus_angle  = 0.3;
    camera.focus_distance = 7.0;

    camera.render(world);
}

void checkeredSphere() {
    HittableList world {};

    auto checker = make_shared<CheckerTexture>(0.32, Color3(.2, .3, .1), Color3(.9, .9, .9));

    world.add(make_shared<Sphere>(Point3(0,-10, 0), 10, make_shared<Lambertian>(checker)));
    world.add(make_shared<Sphere>(Point3(0, 10, 0), 10, make_shared<Lambertian>(checker)));

    world = HittableList(make_shared<BVH_Node>(world));

    Camera camera;

    camera.aspect_ratio      = 16.0 / 9.0;
    camera.image_width       = 400;
    camera.samples_per_pixel = 50;
    camera.max_depth         = 25;

    camera.v_fov     = 20;
    camera.look_from = { 12.5,2,3 };
    camera.look_at   = { 0,0,0 };
    camera.vup      = { 0,1,0 };

    camera.defocus_angle = 0;

    camera.render(world);
}

void earthSphere() {
    auto earth_texture = make_shared<ImageTexture>("assets/textures/1kloc.png");
    auto earth_surface = make_shared<Lambertian>(earth_texture);
    auto globe = make_shared<Sphere>(Point3(0, 0, 0), 2, earth_surface);

    Camera camera {};

    camera.aspect_ratio      = 16.0 / 9.0;
    camera.image_width       = 400;
    camera.samples_per_pixel = 100;
    camera.max_depth         = 50;

    camera.v_fov     = 20;
    camera.look_from = { 0, 0, 12 };
    camera.look_at   = { 0, 0, 0 };
    camera.vup       = { 0, 1, 0 };

    camera.defocus_angle = 0;

    camera.render(HittableList(globe));
}
int main() {
    switch (1) {
        case 1:
            bouncingSphere();
            break;
        case 2:
            checkeredSphere();
            break;
        case 3:
            earthSphere();
            break;
    }
}
