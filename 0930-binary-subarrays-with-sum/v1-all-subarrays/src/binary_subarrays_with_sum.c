#include "binary_subarrays_with_sum.h"

int num_subarrays_with_sum(const int *nums, int n, int goal) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n && sum <= goal; j++) {
            sum += nums[j];
            count += sum == goal;
        }
    }
    return count;
}
