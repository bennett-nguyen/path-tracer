#ifndef HITTABLE_LIST_HPP
#define HITTABLE_LIST_HPP

#include "hittable.hpp"

class HittableList final : public Hittable {
    AABB bounding_box {};
    std::vector<shared_ptr<Hittable>> objects_ {};

public:
    HittableList() = default;
    explicit HittableList(const shared_ptr<Hittable> &object);

    std::vector<shared_ptr<Hittable>>& objects() {
        return objects_;
    }

    [[nodiscard]] const std::vector<shared_ptr<Hittable>>& objects() const {
        return objects_;
    }

    [[nodiscard]] const AABB& boundingBox() const override {
        return bounding_box;
    }

    AABB& boundingBox() override {
        return bounding_box;
    }

    void clear() { objects_.clear(); }
    void add(const shared_ptr<Hittable> &object) {
        objects_.push_back(object);
        boundingBox() = { boundingBox(), object->boundingBox() };
    };

    bool hit(const Ray& ray, const Interval& interval, HitRecord& record) const override {
        double t_closest_so_far = interval.max();
        bool hit_anything = false;

        for (auto const& object : objects_) {
            HitRecord temp_record {};
            if (!object->hit(ray, { interval.min(), t_closest_so_far }, temp_record)) continue;
            hit_anything = true;
            t_closest_so_far = temp_record.t;
            record = temp_record;
        }

        return hit_anything;
    }
};

#endif