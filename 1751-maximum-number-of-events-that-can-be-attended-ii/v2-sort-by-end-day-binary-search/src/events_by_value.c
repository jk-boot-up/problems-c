#include "events_by_value.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int by_end(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

int max_value(int (*events)[3], int n, int k) {
    int (*sorted)[3] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, events, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, by_end);
    int *earlier = xmalloc((size_t)n * sizeof *earlier); /* number of events that end before each one starts */
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = i;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (sorted[mid][1] < sorted[i][0]) lo = mid + 1; else hi = mid;
        }
        earlier[i] = lo;
    }
    int *row = xcalloc((size_t)n + 1, sizeof *row), *next = xcalloc((size_t)n + 1, sizeof *next); /* for the first i events */
    for (int j = 1; j <= k; j++) {
        for (int i = 0; i < n; i++) next[i + 1] = imax(next[i], sorted[i][2] + row[earlier[i]]);
        int *t = row;
        row = next;
        next = t;
    }
    int result = row[n];
    free(sorted);
    free(earlier);
    free(row);
    free(next);
    return result;
}
