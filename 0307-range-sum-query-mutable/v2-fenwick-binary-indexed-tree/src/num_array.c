#include "num_array.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

struct NumArray {
    int n;
    int *values;
    int *tree; /* tree[i] = sum of the i & -i numbers up to the i-th one */
};

static void add(NumArray *a, int i, int delta) {
    for (; i <= a->n; i += i & -i) a->tree[i] += delta;
}

/* Sum of the first i numbers. */
static int prefix(const NumArray *a, int i) {
    int sum = 0;
    for (; i > 0; i -= i & -i) sum += a->tree[i];
    return sum;
}

NumArray *num_array_create(const int *nums, int n) {
    NumArray *a = xmalloc(sizeof *a);
    *a = (NumArray){n, copy_ints(nums, n), xcalloc((size_t)n + 1, sizeof(int))};
    for (int i = 0; i < n; i++) add(a, i + 1, nums[i]);
    return a;
}

void num_array_update(NumArray *a, int index, int val) {
    add(a, index + 1, val - a->values[index]);
    a->values[index] = val;
}

int num_array_sum_range(const NumArray *a, int left, int right) { return prefix(a, right + 1) - prefix(a, left); }

void num_array_free(NumArray *a) {
    free(a->values);
    free(a->tree);
    free(a);
}
