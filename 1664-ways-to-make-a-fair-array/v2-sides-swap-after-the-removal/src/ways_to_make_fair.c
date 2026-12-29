#include "ways_to_make_fair.h"

int ways_to_make_fair(const int *nums, int n) {
    int left[2] = {0}, right[2] = {0}, ways = 0; /* sums at even and odd places on both sides */
    for (int i = 0; i < n; i++) right[i % 2] += nums[i];
    for (int i = 0; i < n; i++) {
        right[i % 2] -= nums[i];
        ways += left[0] + right[1] == left[1] + right[0];
        left[i % 2] += nums[i];
    }
    return ways;
}
