#include "num_array.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

struct NumArray {
    int *values;
};

NumArray *num_array_create(const int *nums, int n) {
    NumArray *a = xmalloc(sizeof *a);
    a->values = copy_ints(nums, n);
    return a;
}

void num_array_update(NumArray *a, int index, int val) { a->values[index] = val; }

int num_array_sum_range(const NumArray *a, int left, int right) {
    int sum = 0;
    for (int i = left; i <= right; i++) sum += a->values[i];
    return sum;
}

void num_array_free(NumArray *a) {
    free(a->values);
    free(a);
}
