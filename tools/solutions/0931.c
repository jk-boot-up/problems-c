//// h
/* A path takes one number of each row; the next one is straight or diagonally below. Returns the smallest possible sum. */
int min_falling_path_sum(int n, int matrix[n][n]);
//// v1
static int fall(int n, int m[n][n], int r, int c) {
    if (r == n) return 0;
    int below = INT_MAX;
    for (int next = imax(0, c - 1); next <= imin(n - 1, c + 1); next++) below = imin(below, fall(n, m, r + 1, next));
    return m[r][c] + below;
}

int min_falling_path_sum(int n, int matrix[n][n]) {
    int best = INT_MAX;
    for (int c = 0; c < n; c++) best = imin(best, fall(n, matrix, 0, c));
    return best;
}
//// v2
int min_falling_path_sum(int n, int matrix[n][n]) {
    int *best = copy_ints(matrix[0], n), *next = xmalloc((size_t)n * sizeof *next); /* best path to each cell of a row */
    for (int r = 1; r < n; r++) {
        for (int c = 0; c < n; c++) {
            int above = best[c];
            if (c > 0) above = imin(above, best[c - 1]);
            if (c < n - 1) above = imin(above, best[c + 1]);
            next[c] = matrix[r][c] + above;
        }
        int *t = best;
        best = next;
        next = t;
    }
    int result = INT_MAX;
    for (int c = 0; c < n; c++) result = imin(result, best[c]);
    free(best);
    free(next);
    return result;
}
//// test
TEST(examples) {
    int one[3][3] = {{2, 1, 3}, {6, 5, 4}, {7, 8, 9}}, two[2][2] = {{-19, 57}, {-40, -5}}, three[1][1] = {{7}};
    CHECK_INT(13, min_falling_path_sum(3, one));
    CHECK_INT(-59, min_falling_path_sum(2, two));
    CHECK_INT(7, min_falling_path_sum(1, three));
}
