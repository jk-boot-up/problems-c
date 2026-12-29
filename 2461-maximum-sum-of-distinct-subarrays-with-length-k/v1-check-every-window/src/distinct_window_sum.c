#include "distinct_window_sum.h"

#include "hash_map.h"
#include "util.h"

long long maximum_subarray_sum(const int *nums, int n, int k) {
    long long best = 0;
    for (int from = 0; from + k <= n; from++) {
        HashMap seen = {0};
        long long sum = 0;
        for (int i = from; i < from + k && map_add(&seen, nums[i]); i++) sum += nums[i];
        if (seen.size == k) best = lmax(best, sum);
        map_free(&seen);
    }
    return best;
}
