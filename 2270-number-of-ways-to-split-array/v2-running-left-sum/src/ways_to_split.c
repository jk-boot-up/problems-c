#include "ways_to_split.h"

int ways_to_split_array(const int *nums, int n) {
    long long left = 0, right = 0;
    int ways = 0;
    for (int i = 0; i < n; i++) right += nums[i];
    for (int i = 0; i < n - 1; i++) {
        left += nums[i];
        right -= nums[i];
        ways += left >= right;
    }
    return ways;
}
