#include "intersection_of_two_arrays_ii.h"

#include "hash_map.h"
#include "vec.h"

Vec intersect(const int *nums1, int n1, const int *nums2, int n2) {
    HashMap count = {0};
    for (int i = 0; i < n1; i++) ++*map_at(&count, nums1[i]);
    Vec out = {0};
    for (int i = 0; i < n2; i++) {
        long long *left = map_find(&count, nums2[i]);
        if (!left || *left == 0) continue;
        vec_push(&out, nums2[i]);
        --*left;
    }
    map_free(&count);
    return out;
}
