#include "replace_non_coprimes.h"

#include "vec.h"

static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

Vec replace_non_coprimes(const int *nums, int n) {
    Vec stack = {0};
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        while (stack.len > 0) {
            int divisor = gcd(vec_top(&stack), x);
            if (divisor == 1) break;
            x = vec_pop(&stack) / divisor * x;
        }
        vec_push(&stack, x);
    }
    return stack;
}
