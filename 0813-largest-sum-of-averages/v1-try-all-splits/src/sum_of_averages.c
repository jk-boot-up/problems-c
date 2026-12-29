#include "sum_of_averages.h"

double largest_sum_of_averages(const int *nums, int n, int k) {
    if (n == 0) return 0;
    if (k == 0) return -1e18; /* not possible */
    double best = 0, sum = 0;
    for (int size = 1; size <= n; size++) {
        sum += nums[size - 1];
        double all = sum / size + largest_sum_of_averages(nums + size, n - size, k - 1);
        if (all > best) best = all;
    }
    return best;
}
