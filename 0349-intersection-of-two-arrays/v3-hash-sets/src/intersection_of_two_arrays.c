#include "intersection_of_two_arrays.h"

#include "hash_map.h"
#include "vec.h"

Vec intersection(const int *nums1, int n1, const int *nums2, int n2) {
    HashMap set = {0};
    for (int i = 0; i < n1; i++) map_add(&set, nums1[i]);
    Vec out = {0};
    for (int i = 0; i < n2; i++) {
        if (map_remove(&set, nums2[i])) vec_push(&out, nums2[i]); /* removed, so it cannot be found twice */
    }
    map_free(&set);
    return out;
}
