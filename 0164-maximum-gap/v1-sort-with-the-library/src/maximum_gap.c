#include "maximum_gap.h"

#include <stdlib.h>

#include "util.h"

int maximum_gap(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), gap = 0;
    sort_ints(sorted, n);
    for (int i = 1; i < n; i++) gap = imax(gap, sorted[i] - sorted[i - 1]);
    free(sorted);
    return gap;
}
