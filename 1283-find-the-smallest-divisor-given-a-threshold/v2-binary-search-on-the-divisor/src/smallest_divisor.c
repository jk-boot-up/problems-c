#include "smallest_divisor.h"

#include "util.h"

static long long quotients(const int *nums, int n, int divisor) {
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += (nums[i] + divisor - 1) / divisor;
    return sum;
}

int smallest_divisor(const int *nums, int n, int threshold) {
    int lo = 1, hi = 1;
    for (int i = 0; i < n; i++) hi = imax(hi, nums[i]);
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (quotients(nums, n, mid) <= threshold) hi = mid; else lo = mid + 1;
    }
    return lo;
}
