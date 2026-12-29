#include "min_cost_to_equalize.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

static long long total(const int *nums, const int *cost, int n, int target) {
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += (long long)abs(nums[i] - target) * cost[i];
    return sum;
}

long long min_cost(const int *nums, const int *cost, int n) {
    int lo = INT_MAX, hi = 0;
    for (int i = 0; i < n; i++) {
        lo = imin(lo, nums[i]);
        hi = imax(hi, nums[i]);
    }
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (total(nums, cost, n, mid) > total(nums, cost, n, mid + 1)) lo = mid + 1; else hi = mid;
    }
    return total(nums, cost, n, lo);
}
