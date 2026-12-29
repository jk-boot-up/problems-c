#include "fixed_bound_subarrays.h"

#include "util.h"

long long count_subarrays(const int *nums, int n, int min_k, int max_k) {
    long long total = 0;
    for (int i = 0; i < n; i++) {
        int min = nums[i], max = nums[i];
        for (int j = i; j < n; j++) {
            min = imin(min, nums[j]);
            max = imax(max, nums[j]);
            if (min < min_k || max > max_k) break;
            total += min == min_k && max == max_k;
        }
    }
    return total;
}
