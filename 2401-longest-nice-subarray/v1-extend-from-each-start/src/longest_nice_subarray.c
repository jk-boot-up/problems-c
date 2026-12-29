#include "longest_nice_subarray.h"

#include "util.h"

int longest_nice_subarray(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int used = 0, j = i;
        while (j < n && (used & nums[j]) == 0) used |= nums[j++];
        best = imax(best, j - i);
    }
    return best;
}
