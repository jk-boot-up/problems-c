#include "contains_duplicate_iii.h"

#include <stdbool.h>

#include "hash_map.h"

/* Division that rounds down for negative numbers, too. */
static long long floor_div(long long a, long long b) { return a / b - (a % b < 0); }

bool contains_nearby_almost_duplicate(const int *nums, int n, int index_diff, int value_diff) {
    long long width = (long long)value_diff + 1;
    HashMap buckets = {0}; /* bucket number -> its only value in the window */
    bool found = false;
    for (int i = 0; i < n && !found; i++) {
        long long x = nums[i], id = floor_div(x, width);
        const long long *below = map_find(&buckets, id - 1), *above = map_find(&buckets, id + 1);
        found = map_has(&buckets, id) || (below && x - *below <= value_diff) || (above && *above - x <= value_diff);
        map_put(&buckets, id, x);
        if (i >= index_diff) map_remove(&buckets, floor_div(nums[i - index_diff], width));
    }
    map_free(&buckets);
    return found;
}
