#include "partition_for_maximum_sum.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_sum_after_partitioning(const int *arr, int n, int k) {
    int *best = xcalloc((size_t)n + 1, sizeof *best); /* best[i]: for the first i numbers */
    for (int i = 1; i <= n; i++) {
        int max = 0;
        for (int length = 1; length <= imin(k, i); length++) {
            max = imax(max, arr[i - length]);
            best[i] = imax(best[i], best[i - length] + max * length);
        }
    }
    int result = best[n];
    free(best);
    return result;
}
