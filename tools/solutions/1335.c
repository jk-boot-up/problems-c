//// h
/*
 * The n jobs are done in order on d days, at least one per day. A day is as hard as its hardest job. Returns the smallest
 * possible sum over all days, or -1.
 */
int min_difficulty(const int *jobs, int n, int d);
//// v1
static int best(const int *jobs, int n, int d) {
    int hardest = 0, result = INT_MAX;
    for (int j = 0; j <= n - d; j++) { /* the last job of the first day */
        hardest = imax(hardest, jobs[j]);
        if (d > 1) result = imin(result, hardest + best(jobs + j + 1, n - j - 1, d - 1));
    }
    return d == 1 ? hardest : result;
}

int min_difficulty(const int *jobs, int n, int d) {
    return n < d ? -1 : best(jobs, n, d);
}
//// v2
int min_difficulty(const int *jobs, int n, int d) {
    const int none = 1000000;
    if (n < d) return -1;
    int *best = xmalloc(((size_t)n + 1) * sizeof *best); /* best[j]: the first j jobs */
    for (int j = 0; j <= n; j++) best[j] = j == 0 ? 0 : none;
    for (int day = 1; day <= d; day++) {
        for (int j = n; j >= 0; j--) {
            int hardest = 0, smallest = none;
            for (int i = j; i >= day; i--) { /* jobs i to j on the last day */
                hardest = imax(hardest, jobs[i - 1]);
                smallest = imin(smallest, best[i - 1] + hardest);
            }
            best[j] = smallest;
        }
    }
    int result = best[n];
    free(best);
    return result;
}
//// v3
int min_difficulty(const int *jobs, int n, int d) {
    if (n < d) return -1;
    size_t size = (size_t)n * sizeof(int);
    int *best = xmalloc(size), *next = xmalloc(size), *stack = xmalloc(size); /* best[j]: the jobs 0 to j */
    best[0] = jobs[0];
    for (int j = 1; j < n; j++) best[j] = imax(best[j - 1], jobs[j]);
    for (int day = 1; day < d; day++) {
        int top = 0;
        for (int j = day; j < n; j++) {
            next[j] = best[j - 1] + jobs[j]; /* job j alone on this day */
            while (top > 0 && jobs[stack[top - 1]] <= jobs[j]) { /* or together with easier ones */
                int i = stack[--top];
                next[j] = imin(next[j], next[i] - jobs[i] + jobs[j]);
            }
            if (top > 0) next[j] = imin(next[j], next[stack[top - 1]]); /* or with a harder one */
            stack[top++] = j;
        }
        int *t = best;
        best = next;
        next = t;
    }
    int result = best[n - 1];
    free(best);
    free(next);
    free(stack);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(7, min_difficulty(INTS(6, 5, 4, 3, 2, 1), 2));
    CHECK_INT(-1, min_difficulty(INTS(9, 9, 9), 4));
    CHECK_INT(3, min_difficulty(INTS(1, 1, 1), 3));
    CHECK_INT(843, min_difficulty(INTS(11, 111, 22, 222, 33, 333, 44, 444), 6));
    CHECK_INT(15, min_difficulty(INTS(7, 1, 7, 1, 7, 1), 3));
    CHECK_INT(5, min_difficulty(INTS(5), 1));
}
