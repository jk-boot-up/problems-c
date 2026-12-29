#include "single_number_iii.h"

void single_number(const int *nums, int n, int out[2]) {
    int x = 0;
    for (int i = 0; i < n; i++) x ^= nums[i];
    unsigned bit = (unsigned)x & (0u - (unsigned)x); /* the lowest 1 of x: here, the two numbers differ */
    out[0] = out[1] = 0;
    for (int i = 0; i < n; i++) out[((unsigned)nums[i] & bit) == 0] ^= nums[i];
}
