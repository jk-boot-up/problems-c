#include "continuous_subarray_sum.h"

#include <stdbool.h>

#include "hash_map.h"

bool check_subarray_sum(const int *nums, int n, int k) {
    HashMap first = {0}; /* remainder of a prefix sum -> index where it occurred first */
    map_put(&first, 0, -1);
    long long rest = 0;
    bool found = false;
    for (int i = 0; i < n && !found; i++) {
        rest = (rest + nums[i]) % k;
        const long long *before = map_find(&first, rest);
        if (before) found = i - *before >= 2;
        else map_put(&first, rest, i);
    }
    map_free(&first);
    return found;
}
