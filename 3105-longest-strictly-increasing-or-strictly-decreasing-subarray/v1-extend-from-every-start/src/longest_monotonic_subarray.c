#include "longest_monotonic_subarray.h"

#include "util.h"

int longest_monotonic_subarray(const int *nums, int n) {
    int best = 1;
    for (int i = 0; i < n; i++) {
        int up = i + 1, down = i + 1;
        while (up < n && nums[up] > nums[up - 1]) up++;
        while (down < n && nums[down] < nums[down - 1]) down++;
        best = imax(best, imax(up, down) - i);
    }
    return best;
}
