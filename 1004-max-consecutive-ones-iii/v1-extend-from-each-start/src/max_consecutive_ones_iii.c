#include "max_consecutive_ones_iii.h"

#include "util.h"

int longest_ones(const int *nums, int n, int k) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int zeros = 0, end = start;
        while (end < n && zeros + 1 - nums[end] <= k) zeros += 1 - nums[end++];
        best = imax(best, end - start);
    }
    return best;
}
