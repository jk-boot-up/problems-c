#include "rearrange_by_sign.h"

void rearrange_array(const int *nums, int n, int *out) {
    int positive = 0, negative = 1; /* where to write next */
    for (int i = 0; i < n; i++) {
        int *at = nums[i] > 0 ? &positive : &negative;
        out[*at] = nums[i];
        *at += 2;
    }
}
