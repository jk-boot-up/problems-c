#include "job_scheduling.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int start, end, profit;
} Job;

static int by_end(const void *a, const void *b) {
    return cmp_int(&((const Job *)a)->end, &((const Job *)b)->end);
}

int job_scheduling(const int *start, const int *end, const int *profit, int n) {
    Job *jobs = xmalloc((size_t)n * sizeof *jobs);
    int *best = xmalloc((size_t)(n + 1) * sizeof *best); /* best[i]: with the first i jobs */
    for (int i = 0; i < n; i++) jobs[i] = (Job){start[i], end[i], profit[i]};
    qsort(jobs, (size_t)n, sizeof *jobs, by_end);
    best[0] = 0;
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = i; /* count the jobs that end at or before this start */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (jobs[mid].end <= jobs[i].start) lo = mid + 1; else hi = mid;
        }
        best[i + 1] = imax(best[i], best[lo] + jobs[i].profit);
    }
    int result = best[n];
    free(jobs);
    free(best);
    return result;
}
