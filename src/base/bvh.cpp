#include "bvh.hpp"

BVH_Node::BVH_Node(std::vector<shared_ptr<Hittable> > &objects, const size_t start, const size_t end) {
    bounding_box = AABB::EMPTY;
    for (int object_idx = start; object_idx < end; object_idx++) {
        bounding_box = { bounding_box, objects[object_idx]->boundingBox() };
    }

    const int longest_axis = bounding_box.longestAxis();
    auto comparator = (longest_axis == 0) ? boxXCompare :
                                 (longest_axis == 1) ? boxYCompare :
                                                       boxZCompare;

    const size_t object_span = end - start;
    if (object_span == 1) {
        left = right = objects[start];
    } else if (object_span == 2) {
        left = objects[start];
        right = objects[start+1];
    } else {
        std::sort(objects.begin() + start, objects.begin() + end, comparator);
        int mid = start + static_cast<int>(object_span * 0.5);
        left = make_shared<BVH_Node>(objects, start, mid);
        right = make_shared<BVH_Node>(objects, mid, end);
    }
}

bool BVH_Node::hit(const Ray &ray_in, const Interval &ray_interval, HitRecord &hit_record) const  {
    if (not bounding_box.hit(ray_in, ray_interval)) {
        return false;
    }

    const bool hit_left = left->hit(ray_in, ray_interval, hit_record);
    const bool hit_right = right->hit(ray_in, { ray_interval.min(), hit_left ? hit_record.t : ray_interval.max() }, hit_record);

    return hit_left or hit_right;
}

bool BVH_Node::boxCompare(const shared_ptr<Hittable> &a, const shared_ptr<Hittable> &b, const int axis_idx) {
    auto a_interval_axis = a->boundingBox().axisInterval(axis_idx);
    auto b_interval_axis = b->boundingBox().axisInterval(axis_idx);
    return a_interval_axis.min() < b_interval_axis.min();
}

bool BVH_Node::boxXCompare(const shared_ptr<Hittable>& a, const shared_ptr<Hittable>&b) {
    return boxCompare(a, b, 0);
}

bool BVH_Node::boxYCompare(const shared_ptr<Hittable>& a, const shared_ptr<Hittable>&b) {
    return boxCompare(a, b, 1);
}

bool BVH_Node::boxZCompare(const shared_ptr<Hittable>& a, const shared_ptr<Hittable>&b) {
    return boxCompare(a, b, 2);
}

AABB& BVH_Node::boundingBox() {
    return bounding_box;
}

const AABB& BVH_Node::boundingBox() const {
    return bounding_box;
}