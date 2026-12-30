#include "covered_intervals.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Orders by rising start, then by falling end. */
static int cmp_interval(const void *a, const void *b) {
    int start = cmp_int(a, b);
    return start != 0 ? start : cmp_int((const int *)b + 1, (const int *)a + 1);
}

int remove_covered_intervals(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), left = 0, end = 0;
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_interval);
    for (int i = 0; i < n; i++) {
        if (sorted[i][1] <= end) continue;
        end = sorted[i][1];
        left++;
    }
    free(sorted);
    return left;
}
