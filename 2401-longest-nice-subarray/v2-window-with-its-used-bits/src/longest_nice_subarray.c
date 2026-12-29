#include "longest_nice_subarray.h"

#include "util.h"

int longest_nice_subarray(const int *nums, int n) {
    int used = 0, from = 0, best = 0;
    for (int i = 0; i < n; i++) {
        while ((used & nums[i]) != 0) used ^= nums[from++];
        used |= nums[i];
        best = imax(best, i - from + 1);
    }
    return best;
}
