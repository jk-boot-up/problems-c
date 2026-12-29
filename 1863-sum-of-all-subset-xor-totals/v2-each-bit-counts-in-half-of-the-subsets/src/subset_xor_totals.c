#include "subset_xor_totals.h"

int subset_xor_sum(const int *nums, int n) {
    int bits = 0;
    for (int i = 0; i < n; i++) bits |= nums[i];
    return bits << (n - 1);
}
