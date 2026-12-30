#include "taxi_earnings.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

long long max_taxi_earnings(int n, int (*rides)[3], int count) {
    Vec *ending = xcalloc((size_t)n + 1, sizeof *ending); /* the rides that end at each point */
    for (int i = 0; i < count; i++) vec_push(&ending[rides[i][1]], i);
    long long *best = xcalloc((size_t)n + 1, sizeof *best);
    for (int p = 1; p <= n; p++) {
        best[p] = best[p - 1];
        for (int i = 0; i < ending[p].len; i++) {
            const int *ride = rides[ending[p].data[i]];
            best[p] = lmax(best[p], best[ride[0]] + p - ride[0] + ride[2]);
        }
    }
    long long result = best[n];
    for (int p = 0; p <= n; p++) vec_free(&ending[p]);
    free(ending);
    free(best);
    return result;
}
