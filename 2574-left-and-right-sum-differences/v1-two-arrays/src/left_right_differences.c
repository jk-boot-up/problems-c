#include "left_right_differences.h"

#include <stdlib.h>

#include "alloc.h"

void left_right_difference(const int *nums, int n, int *out) {
    int *left = xcalloc((size_t)n, sizeof *left), *right = xcalloc((size_t)n, sizeof *right);
    for (int i = 1; i < n; i++) left[i] = left[i - 1] + nums[i - 1];
    for (int i = n - 2; i >= 0; i--) right[i] = right[i + 1] + nums[i + 1];
    for (int i = 0; i < n; i++) out[i] = abs(left[i] - right[i]);
    free(left);
    free(right);
}
