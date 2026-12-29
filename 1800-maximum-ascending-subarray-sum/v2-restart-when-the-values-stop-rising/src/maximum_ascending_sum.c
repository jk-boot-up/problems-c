#include "maximum_ascending_sum.h"

#include "util.h"

int max_ascending_sum(const int *nums, int n) {
    int sum = 0, best = 0;
    for (int i = 0; i < n; i++) {
        sum = i > 0 && nums[i] > nums[i - 1] ? sum + nums[i] : nums[i];
        best = imax(best, sum);
    }
    return best;
}
