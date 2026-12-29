#include "array_partition.h"

#include <stdlib.h>

#include "util.h"

int array_pair_sum(const int *nums, int n) {
    int *a = copy_ints(nums, n), sum = 0;
    sort_ints(a, n);
    for (int i = 0; i < n; i += 2) sum += a[i];
    free(a);
    return sum;
}
