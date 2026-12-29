#include "maximum_increase.h"

#include "util.h"

int maximum_difference(const int *nums, int n) {
    int best = -1;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[j] > nums[i]) best = imax(best, nums[j] - nums[i]);
        }
    }
    return best;
}
