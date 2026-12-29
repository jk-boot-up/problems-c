#include "continuous_subarray_sum.h"

#include <stdbool.h>

bool check_subarray_sum(const int *nums, int n, int k) {
    for (int start = 0; start < n; start++) {
        long long rest = nums[start] % k;
        for (int end = start + 1; end < n; end++) {
            rest = (rest + nums[end]) % k;
            if (rest == 0) return true;
        }
    }
    return false;
}
