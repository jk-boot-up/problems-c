#include "taxi_earnings.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int by_end(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

long long max_taxi_earnings(int n, int (*rides)[3], int count) {
    (void)n;
    int (*r)[3] = xmalloc((size_t)count * sizeof *r);
    memcpy(r, rides, (size_t)count * sizeof *r);
    qsort(r, (size_t)count, sizeof *r, by_end);
    long long *best = xcalloc((size_t)count + 1, sizeof *best); /* best[i]: with the first i rides */
    for (int i = 0; i < count; i++) {
        int lo = 0, hi = i; /* search the number of rides that end before this one starts */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (r[mid][1] <= r[i][0]) lo = mid + 1; else hi = mid;
        }
        best[i + 1] = lmax(best[i], best[lo] + r[i][1] - r[i][0] + r[i][2]);
    }
    long long result = best[count];
    free(r);
    free(best);
    return result;
}
