#include "fixed_bound_subarrays.h"

#include "util.h"

long long count_subarrays(const int *nums, int n, int min_k, int max_k) {
    long long total = 0;
    int last_min = -1, last_max = -1, last_bad = -1;
    for (int i = 0; i < n; i++) {
        if (nums[i] == min_k) last_min = i;
        if (nums[i] == max_k) last_max = i;
        if (nums[i] < min_k || nums[i] > max_k) last_bad = i;
        total += imax(0, imin(last_min, last_max) - last_bad);
    }
    return total;
}
