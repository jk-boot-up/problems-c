#include "two_sum.h"

#include "hash_map.h"

void two_sum(const int *nums, int n, int target, int out[2]) {
    HashMap seen = {0}; /* value -> index */
    for (int i = 0; i < n; i++) {
        long long *j = map_find(&seen, (long long)target - nums[i]);
        if (j) {
            out[0] = (int)*j;
            out[1] = i;
            break;
        }
        map_put(&seen, nums[i], i);
    }
    map_free(&seen);
}
