#include "majority_element_ii.h"

#include "hash_map.h"
#include "vec.h"

Vec majority_element(const int *nums, int n) {
    HashMap count = {0};
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (++*map_at(&count, nums[i]) == n / 3 + 1) vec_push(&out, nums[i]);
    }
    map_free(&count);
    return out;
}
