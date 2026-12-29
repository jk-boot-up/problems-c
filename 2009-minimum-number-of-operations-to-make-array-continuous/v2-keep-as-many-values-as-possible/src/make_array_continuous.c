#include "make_array_continuous.h"

#include <stdlib.h>

#include "util.h"

int min_operations(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), m = 1, keep = 0;
    sort_ints(sorted, n);
    for (int i = 1; i < n; i++) {
        if (sorted[i] != sorted[m - 1]) sorted[m++] = sorted[i]; /* drop repeated values */
    }
    for (int from = 0, to = 0; to < m; to++) {
        while (sorted[to] - sorted[from] >= n) from++;
        keep = imax(keep, to - from + 1);
    }
    free(sorted);
    return n - keep;
}
