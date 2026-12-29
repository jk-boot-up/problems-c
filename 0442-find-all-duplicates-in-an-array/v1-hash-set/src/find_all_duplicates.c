#include "find_all_duplicates.h"

#include "hash_map.h"
#include "vec.h"

Vec find_duplicates(const int *nums, int n) {
    HashMap seen = {0};
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (!map_add(&seen, nums[i])) vec_push(&out, nums[i]);
    }
    map_free(&seen);
    return out;
}
