#include "maximum_ascending_sum.h"

#include "util.h"

int max_ascending_sum(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int sum = nums[i];
        for (int j = i + 1; j < n && nums[j] > nums[j - 1]; j++) sum += nums[j];
        best = imax(best, sum);
    }
    return best;
}
