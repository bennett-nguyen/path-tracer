#ifndef BVH_HPP
#define BVH_HPP

#include <algorithm>
#include "hittable_list.hpp"

class BVH_Node : public Hittable {
    shared_ptr<Hittable> left {};
    shared_ptr<Hittable> right {};
    AABB bounding_box {};

public:
    BVH_Node(std::vector<shared_ptr<Hittable>> &objects, size_t start, size_t end);
    explicit BVH_Node(HittableList list) : BVH_Node(list.objects(), 0, list.objects().size()) {}

    bool hit(const Ray& ray_in, const Interval& ray_interval, HitRecord& hit_record) const override;

    AABB& boundingBox() override;
    [[nodiscard]] const AABB& boundingBox() const override;

    static bool boxCompare(const shared_ptr<Hittable>& a, const shared_ptr<Hittable>&b, int axis_idx);
    static bool boxXCompare(const shared_ptr<Hittable>& a, const shared_ptr<Hittable>&b);
    static bool boxYCompare(const shared_ptr<Hittable>& a, const shared_ptr<Hittable>&b);
    static bool boxZCompare(const shared_ptr<Hittable>& a, const shared_ptr<Hittable>&b);
};

#endif