//// h
/*
 * A player starts with 0 points and draws numbers from 1 to max_pts, all equally likely, while having fewer than k points.
 * Returns the probability to end with at most n points (0 <= k <= n).
 */
double new_21_game(int n, int k, int max_pts);
//// v1
double new_21_game(int n, int k, int max_pts) {
    double *win = xcalloc((size_t)(k + max_pts), sizeof *win); /* probability of a good end from each number of points */
    for (int p = k; p < k + max_pts; p++) win[p] = p <= n;
    for (int p = k - 1; p >= 0; p--) {
        for (int draw = 1; draw <= max_pts; draw++) win[p] += win[p + draw];
        win[p] /= max_pts;
    }
    double result = win[0];
    free(win);
    return result;
}
//// v2
double new_21_game(int n, int k, int max_pts) {
    if (k == 0) return 1;
    double *reach = xmalloc(((size_t)n + 1) * sizeof *reach), window = 1, result = 0;
    reach[0] = 1;
    for (int i = 1; i <= n; i++) {
        reach[i] = window / max_pts;
        if (i < k) window += reach[i];
        else result += reach[i];
        if (i >= max_pts && i - max_pts < k) window -= reach[i - max_pts];
    }
    free(reach);
    return result;
}
//// test
TEST(examples) {
    CHECK_NEAR(1.0, new_21_game(10, 1, 10));
    CHECK_NEAR(0.6, new_21_game(6, 1, 10));
    CHECK_NEAR(0.73278, new_21_game(21, 17, 10));
    CHECK_NEAR(1.0, new_21_game(0, 0, 1));
}
