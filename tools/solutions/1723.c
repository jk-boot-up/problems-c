//// h
/*
 * Each of the n <= 12 jobs is given to one of k workers. Returns the smallest possible working time of the worker who works
 * longest.
 */
int minimum_time_required(const int *jobs, int n, int k);
//// v1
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
//// v2
int minimum_time_required(const int *jobs, int n, int k) {
    int all = 1 << n, *sum = xcalloc((size_t)all, sizeof *sum); /* total time of each set of jobs */
    for (int mask = 1; mask < all; mask++) sum[mask] = sum[mask & (mask - 1)] + jobs[__builtin_ctz((unsigned)mask)];
    int *time = copy_ints(sum, all); /* one worker does everything */
    for (int worker = 2; worker <= k; worker++) {
        for (int mask = all - 1; mask > 0; mask--) {
            for (int mine = mask; mine > 0; mine = (mine - 1) & mask) {
                time[mask] = imin(time[mask], imax(sum[mine], time[mask ^ mine]));
            }
        }
    }
    int result = time[all - 1];
    free(sum);
    free(time);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(3, minimum_time_required(INTS(3, 2, 3), 3));
    CHECK_INT(11, minimum_time_required(INTS(1, 2, 4, 7, 8), 2));
    CHECK_INT(10, minimum_time_required(INTS(10), 1));
    CHECK_INT(12, minimum_time_required(INTS(5, 5, 4, 4, 4), 2));
}
