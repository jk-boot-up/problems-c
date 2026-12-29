#include "maximum_increase.h"

#include "util.h"

int maximum_difference(const int *nums, int n) {
    int min = nums[0], best = -1;
    for (int i = 1; i < n; i++) {
        if (nums[i] > min) best = imax(best, nums[i] - min);
        else min = nums[i];
    }
    return best;
}
