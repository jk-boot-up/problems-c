#include "house_robber_ii.h"

#include "util.h"

static int rob_line(const int *nums, int lo, int hi) {
    int prev2 = 0, prev1 = 0;
    for (int i = lo; i <= hi; i++) {
        int cur = imax(prev1, prev2 + nums[i]);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int rob(const int *nums, int n) {
    if (n == 1) return nums[0];
    return imax(rob_line(nums, 0, n - 2), rob_line(nums, 1, n - 1));
}
