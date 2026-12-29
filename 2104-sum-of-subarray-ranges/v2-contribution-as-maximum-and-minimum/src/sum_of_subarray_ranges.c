#include "sum_of_subarray_ranges.h"

#include "vec.h"

/* Returns the sum of the largest sign * nums[i] over all contiguous parts. */
static long long sum_of_maxima(const int *nums, int n, long long sign) {
    long long sum = 0;
    Vec stack = {0};
    for (int r = 0; r <= n; r++) {
        while (stack.len > 0 && (r == n || sign * nums[r] > sign * nums[vec_top(&stack)])) {
            int i = vec_pop(&stack), l = stack.len == 0 ? -1 : vec_top(&stack);
            sum += sign * nums[i] * (i - l) * (r - i); /* the parts in which nums[i] is the largest */
        }
        vec_push(&stack, r);
    }
    vec_free(&stack);
    return sum;
}

long long sub_array_ranges(const int *nums, int n) { return sum_of_maxima(nums, n, 1) + sum_of_maxima(nums, n, -1); }
