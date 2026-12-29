#include "ordered_triplet_value.h"

#include "util.h"

long long maximum_triplet_value(const int *nums, int n) {
    long long best = 0;
    int max = 0, difference = 0;
    for (int i = 0; i < n; i++) {
        best = lmax(best, (long long)difference * nums[i]);
        difference = imax(difference, max - nums[i]);
        max = imax(max, nums[i]);
    }
    return best;
}
