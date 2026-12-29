#include "distinct_window_sum.h"

#include "hash_map.h"
#include "util.h"

long long maximum_subarray_sum(const int *nums, int n, int k) {
    HashMap last = {0}; /* value -> its last index */
    long long sum = 0, best = 0;
    int from = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        int start = imax(from, imax(i - k + 1, (int)map_get(&last, nums[i], -1) + 1));
        while (from < start) sum -= nums[from++];
        map_put(&last, nums[i], i);
        if (i - from + 1 == k) best = lmax(best, sum);
    }
    map_free(&last);
    return best;
}
