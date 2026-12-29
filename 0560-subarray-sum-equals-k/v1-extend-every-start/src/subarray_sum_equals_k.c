#include "subarray_sum_equals_k.h"

int subarray_sum(const int *nums, int n, int k) {
    int count = 0;
    for (int start = 0; start < n; start++) {
        int sum = 0;
        for (int end = start; end < n; end++) {
            sum += nums[end];
            if (sum == k) count++;
        }
    }
    return count;
}
