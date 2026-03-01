#include "hittable_list.hpp"

HittableList::HittableList(const shared_ptr<Hittable> &object) {
    objects().push_back(object);
}
