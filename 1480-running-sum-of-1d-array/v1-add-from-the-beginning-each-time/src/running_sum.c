#include "running_sum.h"

void running_sum(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = 0; j <= i; j++) out[i] += nums[j];
    }
}
