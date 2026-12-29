#include "pivot_partition.h"

#include "util.h"

void pivot_array(const int *nums, int n, int pivot, int *out) {
    for (int group = -1; group <= 1; group++) {
        for (int i = 0; i < n; i++) {
            if (cmp_int(&nums[i], &pivot) == group) *out++ = nums[i];
        }
    }
}
