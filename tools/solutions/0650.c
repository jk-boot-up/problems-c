//// h
/* A text has one letter. Returns the fewest steps, each "copy all" or "paste", until it has n letters. */
int min_steps(int n);
//// v1
int min_steps(int n) {
    int *best = xcalloc((size_t)n + 1, sizeof *best);
    for (int i = 2; i <= n; i++) {
        best[i] = i;
        for (int d = 2; d < i; d++) {
            if (i % d == 0) best[i] = imin(best[i], best[d] + i / d);
        }
    }
    int result = best[n];
    free(best);
    return result;
}
//// v2
int min_steps(int n) {
    int steps = 0;
    for (int d = 2; d * d <= n; d++) {
        for (; n % d == 0; n /= d) steps += d;
    }
    return n > 1 ? steps + n : steps; /* the rest is a prime number */
}
//// test
TEST(steps) {
    int cases[][2] = {{1, 0}, {2, 2}, {3, 3}, {4, 4}, {6, 5}, {9, 6}, {997, 997}, {1000, 21}};
    for (int i = 0; i < 8; i++) CHECK_INT(cases[i][1], min_steps(cases[i][0]));
}
