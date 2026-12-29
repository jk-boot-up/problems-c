#include "running_sum.h"

void running_sum(const int *nums, int n, int *out) {
    int sum = 0;
    for (int i = 0; i < n; i++) out[i] = sum += nums[i];
}
