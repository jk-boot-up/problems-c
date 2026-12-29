#include "wiggle_subsequence.h"

#include "util.h"

int wiggle_max_length(const int *nums, int n) {
    int up = 1, down = 1;
    for (int i = 1; i < n; i++) {
        if (nums[i] > nums[i - 1]) up = down + 1;
        else if (nums[i] < nums[i - 1]) down = up + 1;
    }
    return imax(up, down);
}
