#include "bounded_maximum.h"

#include "util.h"

int num_subarray_bounded_max(const int *nums, int n, int left, int right) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        int max = 0;
        for (int j = i; j < n; j++) {
            max = imax(max, nums[j]);
            if (max > right) break;
            total += max >= left;
        }
    }
    return total;
}
