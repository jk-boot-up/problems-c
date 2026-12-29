#include "longest_maximum_and.h"

#include "util.h"

int longest_subarray(const int *nums, int n) {
    int max = 0, best = 0;
    for (int i = 0; i < n; i++) {
        int all = nums[i];
        for (int j = i; j < n; j++) {
            all &= nums[j];
            if (all > max) {
                max = all;
                best = 0;
            }
            if (all == max) best = imax(best, j - i + 1);
        }
    }
    return best;
}
