//// h
/* Job i runs from start[i] to end[i] and earns profit[i]. Returns the largest profit of jobs that do not overlap. */
int job_scheduling(const int *start, const int *end, const int *profit, int n);
//// v1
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
//// v2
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
//// test
TEST(examples) {
    CHECK_INT(120, job_scheduling((int[]){1, 2, 3, 3}, (int[]){3, 4, 5, 6}, (int[]){50, 10, 40, 70}, 4));
    CHECK_INT(150, job_scheduling((int[]){1, 2, 3, 4, 6}, (int[]){3, 5, 10, 6, 9}, (int[]){20, 20, 100, 70, 60}, 5));
    CHECK_INT(6, job_scheduling((int[]){1, 1, 1}, (int[]){2, 3, 4}, (int[]){5, 6, 4}, 3));
    CHECK_INT(7, job_scheduling((int[]){1}, (int[]){9}, (int[]){7}, 1));
}
