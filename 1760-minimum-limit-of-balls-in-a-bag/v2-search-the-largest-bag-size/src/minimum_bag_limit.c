#include "minimum_bag_limit.h"

#include "util.h"

int minimum_size(const int *nums, int n, int max_operations) {
    int lo = 1, hi = 1;
    for (int i = 0; i < n; i++) hi = imax(hi, nums[i]);
    while (lo < hi) {
        int limit = lo + (hi - lo) / 2;
        long long operations = 0;
        for (int i = 0; i < n; i++) operations += (nums[i] - 1) / limit;
        if (operations <= max_operations) hi = limit; else lo = limit + 1;
    }
    return lo;
}
