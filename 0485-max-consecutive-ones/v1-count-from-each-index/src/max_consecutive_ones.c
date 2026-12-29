#include "max_consecutive_ones.h"

#include "util.h"

int find_max_consecutive_ones(const int *nums, int n) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int end = start;
        while (end < n && nums[end] == 1) end++;
        best = imax(best, end - start);
    }
    return best;
}
