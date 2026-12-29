#include "difference_of_two_arrays.h"

#include <stdlib.h>

#include "hash_map.h"
#include "vec.h"

static HashMap set_of(const int *nums, int n) {
    HashMap set = {0};
    for (int i = 0; i < n; i++) map_add(&set, nums[i]);
    return set;
}

/* The values of a that are not in b. */
static Vec only_in(const HashMap *a, const HashMap *b) {
    Vec out = {0};
    for (MapEntry *e = map_next(a, NULL); e; e = map_next(a, e)) {
        if (!map_has(b, e->key)) vec_push(&out, (int)e->key);
    }
    return out;
}

Vec2 find_difference(const int *nums1, int n1, const int *nums2, int n2) {
    HashMap a = set_of(nums1, n1), b = set_of(nums2, n2);
    Vec2 out = {0};
    vec2_push(&out, only_in(&a, &b));
    vec2_push(&out, only_in(&b, &a));
    map_free(&a);
    map_free(&b);
    return out;
}
