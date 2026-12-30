#include "job_scheduling.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int start, end, profit;
} Job;

static int by_start(const void *a, const void *b) {
    return cmp_int(&((const Job *)a)->start, &((const Job *)b)->start);
}

int job_scheduling(const int *start, const int *end, const int *profit, int n) {
    Job *jobs = xmalloc((size_t)n * sizeof *jobs);
    int *best = xmalloc((size_t)(n + 1) * sizeof *best); /* best[i]: with the jobs from i on */
    for (int i = 0; i < n; i++) jobs[i] = (Job){start[i], end[i], profit[i]};
    qsort(jobs, (size_t)n, sizeof *jobs, by_start);
    best[n] = 0;
    for (int i = n - 1; i >= 0; i--) {
        int next = i + 1;
        while (next < n && jobs[next].start < jobs[i].end) next++;
        best[i] = imax(best[i + 1], jobs[i].profit + best[next]);
    }
    int result = best[0];
    free(jobs);
    free(best);
    return result;
}
