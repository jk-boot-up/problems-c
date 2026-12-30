//// h
/*
 * Each of the n jobs has a difficulty and a profit; each of the m workers does at most one job that is not too difficult,
 * and a job can be done by several. Returns the largest total profit.
 */
int max_profit_assignment(const int *difficulty, const int *profit, int n, const int *worker, int m);
//// v1
int max_profit_assignment(const int *difficulty, const int *profit, int n, const int *worker, int m) {
    int (*jobs)[2] = xmalloc((size_t)n * sizeof *jobs), *abilities = copy_ints(worker, m); /* {difficulty, profit} */
    for (int i = 0; i < n; i++) {
        jobs[i][0] = difficulty[i];
        jobs[i][1] = profit[i];
    }
    qsort(jobs, (size_t)n, sizeof *jobs, cmp_first);
    sort_ints(abilities, m);
    int total = 0, best = 0, next = 0;
    for (int i = 0; i < m; i++) {
        while (next < n && jobs[next][0] <= abilities[i]) best = imax(best, jobs[next++][1]);
        total += best;
    }
    free(jobs);
    free(abilities);
    return total;
}
//// v2
int max_profit_assignment(const int *difficulty, const int *profit, int n, const int *worker, int m) {
    int max = 0, total = 0;
    for (int i = 0; i < m; i++) max = imax(max, worker[i]);
    int *best = xcalloc((size_t)max + 1, sizeof *best); /* best profit up to each difficulty */
    for (int i = 0; i < n; i++) {
        if (difficulty[i] <= max) best[difficulty[i]] = imax(best[difficulty[i]], profit[i]);
    }
    for (int d = 1; d <= max; d++) best[d] = imax(best[d], best[d - 1]);
    for (int i = 0; i < m; i++) total += best[worker[i]];
    free(best);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(100, max_profit_assignment((int[]){2, 4, 6, 8, 10}, (int[]){10, 20, 30, 40, 50}, 5, INTS(4, 5, 6, 7)));
    CHECK_INT(0, max_profit_assignment((int[]){85, 47, 57}, (int[]){24, 66, 99}, 3, INTS(40, 25, 25)));
    CHECK_INT(120, max_profit_assignment((int[]){5, 3, 5}, (int[]){10, 60, 20}, 3, INTS(9, 4, 2)));
}
