#include "two_sum.h"

void two_sum(const int *nums, int n, int target, int out[2]) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[i] + nums[j] == target) {
                out[0] = i;
                out[1] = j;
                return;
            }
        }
    }
}
