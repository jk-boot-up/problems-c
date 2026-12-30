#include "num_array.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

struct NumArray {
    int *nums;
};

NumArray *num_array_create(const int *nums, int n) {
    NumArray *a = xmalloc(sizeof *a);
    a->nums = copy_ints(nums, n);
    return a;
}

int num_array_sum_range(const NumArray *a, int left, int right) {
    int sum = 0;
    for (int i = left; i <= right; i++) sum += a->nums[i];
    return sum;
}

void num_array_free(NumArray *a) {
    free(a->nums);
    free(a);
}
