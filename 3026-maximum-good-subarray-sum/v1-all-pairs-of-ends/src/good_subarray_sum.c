#include "good_subarray_sum.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

long long maximum_subarray_sum(const int *nums, int n, int k) {
    long long best = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            if (llabs((long long)nums[i] - nums[j]) == k) best = lmax(best, sum);
        }
    }
    return best == LLONG_MIN ? 0 : best;
}
