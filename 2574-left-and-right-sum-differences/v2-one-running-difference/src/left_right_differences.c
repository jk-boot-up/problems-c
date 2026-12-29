#include "left_right_differences.h"

#include <stdlib.h>

void left_right_difference(const int *nums, int n, int *out) {
    int left = 0, right = 0;
    for (int i = 0; i < n; i++) right += nums[i];
    for (int i = 0; i < n; i++) {
        right -= nums[i];
        out[i] = abs(left - right);
        left += nums[i];
    }
}
