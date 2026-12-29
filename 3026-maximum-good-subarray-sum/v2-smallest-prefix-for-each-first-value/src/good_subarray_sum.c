#include "good_subarray_sum.h"

#include <limits.h>

#include "hash_map.h"
#include "util.h"

long long maximum_subarray_sum(const int *nums, int n, int k) {
    HashMap before = {0}; /* first value -> smallest prefix sum in front of it */
    long long sum = 0, best = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        long long x = nums[i], firsts[] = {x - k, x + k};
        map_put(&before, x, lmin(map_get(&before, x, sum), sum));
        sum += x;
        for (int f = 0; f < 2; f++) {
            const long long *prefix = map_find(&before, firsts[f]);
            if (prefix) best = lmax(best, sum - *prefix);
        }
    }
    map_free(&before);
    return best == LLONG_MIN ? 0 : best;
}
