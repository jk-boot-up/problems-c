#include "minimum_bitwise_array.h"

void min_bitwise_array(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int x = nums[i], above = (x + 1) & -(x + 1); /* the lowest zero of x */
        out[i] = x == 2 ? -1 : x - above / 2;
    }
}
