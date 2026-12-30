#include "num_array.h"

#include <stdlib.h>

#include "alloc.h"

struct NumArray {
    int *prefix; /* prefix[i] = sum of the first i numbers */
};

NumArray *num_array_create(const int *nums, int n) {
    NumArray *a = xmalloc(sizeof *a);
    a->prefix = xmalloc(((size_t)n + 1) * sizeof *a->prefix);
    a->prefix[0] = 0;
    for (int i = 0; i < n; i++) a->prefix[i + 1] = a->prefix[i] + nums[i];
    return a;
}

int num_array_sum_range(const NumArray *a, int left, int right) { return a->prefix[right + 1] - a->prefix[left]; }

void num_array_free(NumArray *a) {
    free(a->prefix);
    free(a);
}
