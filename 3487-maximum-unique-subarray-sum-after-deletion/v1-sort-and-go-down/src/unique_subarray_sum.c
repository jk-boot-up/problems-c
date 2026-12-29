#include "unique_subarray_sum.h"

#include <stdlib.h>

#include "util.h"

int max_sum(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int sum = sorted[n - 1];
    for (int i = n - 2; i >= 0 && sorted[i] > 0; i--) {
        if (sorted[i] != sorted[i + 1]) sum += sorted[i];
    }
    free(sorted);
    return sum;
}
