#include "finish_all_jobs.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Gives the jobs from index i down to 0 to the workers; max is the longest time so far. */
static void assign(const int *jobs, int i, int *time, int k, int max, int *best) {
    if (max >= *best) return;
    if (i < 0) {
        *best = max;
        return;
    }
    for (int w = 0; w < k; w++) {
        bool same_as_before = false;
        for (int p = 0; p < w; p++) same_as_before |= time[p] == time[w];
        if (same_as_before) continue;
        time[w] += jobs[i];
        assign(jobs, i - 1, time, k, imax(max, time[w]), best);
        time[w] -= jobs[i];
    }
}

int minimum_time_required(const int *jobs, int n, int k) {
    int *sorted = copy_ints(jobs, n), *time = xcalloc((size_t)k, sizeof *time), best = INT_MAX;
    sort_ints(sorted, n);
    assign(sorted, n - 1, time, k, 0, &best);
    free(sorted);
    free(time);
    return best;
}
