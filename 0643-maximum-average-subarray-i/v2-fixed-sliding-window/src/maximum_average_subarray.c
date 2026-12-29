#include "maximum_average_subarray.h"

#include "util.h"

double find_max_average(const int *nums, int n, int k) {
    long long sum = 0;
    for (int i = 0; i < k; i++) sum += nums[i];
    long long best = sum;
    for (int i = k; i < n; i++) {
        sum += nums[i] - nums[i - k];
        best = lmax(best, sum);
    }
    return (double)best / k;
}
