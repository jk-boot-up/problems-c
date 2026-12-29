#include "subarray_sum_equals_k.h"

#include "hash_map.h"

int subarray_sum(const int *nums, int n, int k) {
    HashMap seen = {0}; /* prefix sum -> how often it occurred */
    map_put(&seen, 0, 1);
    int sum = 0, count = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        count += (int)map_get(&seen, sum - k, 0);
        ++*map_at(&seen, sum);
    }
    map_free(&seen);
    return count;
}
