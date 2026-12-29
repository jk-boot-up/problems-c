#include "minimum_bitwise_array.h"

void min_bitwise_array(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int p = nums[i], low = ~p & (p + 1); /* the lowest 0 bit */
        out[i] = p == 2 ? -1 : p - low / 2;
    }
}
