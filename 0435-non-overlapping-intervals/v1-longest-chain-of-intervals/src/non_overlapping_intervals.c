#include "non_overlapping_intervals.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int erase_overlap_intervals(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_first);
    int best = 0;
    int *keep = xmalloc((size_t)n * sizeof *keep); /* most intervals of a chain that ends with this one */
    for (int i = 0; i < n; i++) {
        keep[i] = 1;
        for (int j = 0; j < i; j++) {
            if (sorted[j][1] <= sorted[i][0]) keep[i] = imax(keep[i], keep[j] + 1);
        }
        best = imax(best, keep[i]);
    }
    free(keep);
    free(sorted);
    return n - best;
}
