#include "minimum_bitwise_array.h"

void min_bitwise_array(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        out[i] = -1;
        for (int bit = 1 << 29; bit > 0 && out[i] < 0; bit >>= 1) {
            int a = x - bit;
            if ((x & bit) != 0 && (a | (a + 1)) == x) out[i] = a;
        }
    }
}
