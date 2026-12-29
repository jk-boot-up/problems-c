#include "sum_of_subarray_ranges.h"

#include "util.h"

long long sub_array_ranges(const int *nums, int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        int min = nums[i], max = nums[i];
        for (int j = i + 1; j < n; j++) {
            min = imin(min, nums[j]);
            max = imax(max, nums[j]);
            sum += (long long)max - min;
        }
    }
    return sum;
}
