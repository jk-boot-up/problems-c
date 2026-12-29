#include "count_range_sums.h"

int count_range_sum(const int *nums, int n, int lower, int upper) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            count += lower <= sum && sum <= upper;
        }
    }
    return count;
}
