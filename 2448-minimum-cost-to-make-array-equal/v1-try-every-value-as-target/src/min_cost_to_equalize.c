#include "min_cost_to_equalize.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

long long min_cost(const int *nums, const int *cost, int n) {
    long long best = LLONG_MAX;
    for (int t = 0; t < n; t++) {
        long long total = 0;
        for (int i = 0; i < n; i++) total += (long long)abs(nums[i] - nums[t]) * cost[i];
        best = lmin(best, total);
    }
    return best;
}
