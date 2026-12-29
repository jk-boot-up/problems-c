#include "longest_maximum_and.h"

#include "util.h"

int longest_subarray(const int *nums, int n) {
    int max = 0, run = 0, best = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] > max) {
            max = nums[i];
            run = best = 0;
        }
        run = nums[i] == max ? run + 1 : 0;
        best = imax(best, run);
    }
    return best;
}
