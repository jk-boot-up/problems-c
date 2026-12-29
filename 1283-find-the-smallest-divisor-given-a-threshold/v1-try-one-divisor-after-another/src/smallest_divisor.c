#include "smallest_divisor.h"

static long long quotients(const int *nums, int n, int divisor) {
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += (nums[i] + divisor - 1) / divisor;
    return sum;
}

int smallest_divisor(const int *nums, int n, int threshold) {
    int divisor = 1;
    while (quotients(nums, n, divisor) > threshold) divisor++;
    return divisor;
}
