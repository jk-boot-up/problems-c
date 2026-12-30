//// h
/* Returns the number of squares of any size that contain only ones. */
int count_squares(int m, int n, int matrix[m][n]);
//// v1
/* Returns whether the square of side k + 1 at (r, c) fits and its last row and column contain only ones. */
static bool border(int m, int n, int matrix[m][n], int r, int c, int k) {
    if (r + k >= m || c + k >= n) return false;
    for (int i = 0; i <= k; i++) {
        if (matrix[r + k][c + i] == 0 || matrix[r + i][c + k] == 0) return false;
    }
    return true;
}

int count_squares(int m, int n, int matrix[m][n]) {
    int total = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            for (int k = 0; border(m, n, matrix, r, c, k); k++) total++;
        }
    }
    return total;
}
//// v2
int count_squares(int m, int n, int matrix[m][n]) {
    int *side = xcalloc((size_t)n + 1, sizeof *side), total = 0; /* largest square that ends in each cell of a row */
    for (int r = 0; r < m; r++) {
        int diagonal = 0;
        for (int c = 1; c <= n; c++) {
            int above = side[c];
            side[c] = matrix[r][c - 1] == 0 ? 0 : 1 + imin(diagonal, imin(above, side[c - 1]));
            total += side[c];
            diagonal = above;
        }
    }
    free(side);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(15, count_squares(GRID(4, {0, 1, 1, 1}, {1, 1, 1, 1}, {0, 1, 1, 1})));
    CHECK_INT(7, count_squares(GRID(3, {1, 0, 1}, {1, 1, 0}, {1, 1, 0})));
    CHECK_INT(0, count_squares(GRID(1, {0})));
    CHECK_INT(5, count_squares(GRID(2, {1, 1}, {1, 1})));
}
