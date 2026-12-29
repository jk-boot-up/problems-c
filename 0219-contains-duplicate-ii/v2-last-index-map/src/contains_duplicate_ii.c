#include "contains_duplicate_ii.h"

#include <stdbool.h>

#include "hash_map.h"

bool contains_nearby_duplicate(const int *nums, int n, int k) {
    HashMap last = {0}; /* value -> its last index */
    bool found = false;
    for (int i = 0; i < n && !found; i++) {
        long long *j = map_find(&last, nums[i]);
        found = j && i - *j <= k;
        map_put(&last, nums[i], i);
    }
    map_free(&last);
    return found;
}
