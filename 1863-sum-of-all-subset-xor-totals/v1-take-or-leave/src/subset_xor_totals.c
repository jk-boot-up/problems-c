#include "subset_xor_totals.h"

static int sum(const int *nums, int n, int chosen) {
    return n == 0 ? chosen : sum(nums + 1, n - 1, chosen) + sum(nums + 1, n - 1, chosen ^ nums[0]);
}

int subset_xor_sum(const int *nums, int n) { return sum(nums, n, 0); }
