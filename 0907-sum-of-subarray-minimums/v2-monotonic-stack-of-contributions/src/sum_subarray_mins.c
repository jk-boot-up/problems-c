#include "sum_subarray_mins.h"

#include "vec.h"

int sum_subarray_mins(const int *arr, int n) {
    Vec stack = {0};
    long long sum = 0;
    for (int r = 0; r <= n; r++) {
        while (stack.len > 0 && (r == n || arr[vec_top(&stack)] >= arr[r])) {
            int i = vec_pop(&stack), l = stack.len > 0 ? vec_top(&stack) : -1;
            sum += (long long)arr[i] * (i - l) * (r - i);
        }
        vec_push(&stack, r);
    }
    vec_free(&stack);
    return (int)(sum % 1000000007);
}
