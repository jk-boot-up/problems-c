#include "non_overlapping_intervals.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

static int by_end(const void *a, const void *b) {
    int x = ((const int *)a)[1], y = ((const int *)b)[1];
    return (x > y) - (x < y);
}

int erase_overlap_intervals(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, by_end);
    int removed = 0, end = INT_MIN;
    for (int i = 0; i < n; i++) {
        if (sorted[i][0] >= end) end = sorted[i][1];
        else removed++;
    }
    free(sorted);
    return removed;
}
