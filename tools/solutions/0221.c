//// h
/* The rows are strings of '0' and '1'. Returns the area of the largest square of ones. */
int maximal_square(int m, int n, char matrix[m][n + 1]);
//// v1
int maximal_square(int m, int n, char matrix[m][n + 1]) {
    int best = 0;
    int (*width)[n] = xcalloc((size_t)m, sizeof *width); /* number of ones that end at a cell */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (matrix[r][c] == '0') continue;
            width[r][c] = c == 0 ? 1 : width[r][c - 1] + 1;
            int narrow = n;
            for (int h = 1; h <= r + 1; h++) {
                narrow = imin(narrow, width[r - h + 1][c]);
                if (narrow < h) break;
                best = imax(best, h);
            }
        }
    }
    free(width);
    return best * best;
}
//// v2
int maximal_square(int m, int n, char matrix[m][n + 1]) {
    int best = 0;
    int (*side)[n + 1] = xcalloc((size_t)m + 1, sizeof *side); /* largest square whose last cell is this one */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (matrix[i - 1][j - 1] == '1') {
                side[i][j] = 1 + imin(side[i - 1][j - 1], imin(side[i - 1][j], side[i][j - 1]));
                best = imax(best, side[i][j]);
            }
        }
    }
    free(side);
    return best * best;
}
//// test
TEST(example) {
    CHECK_INT(4, maximal_square(CGRID(5, "10100", "10111", "11111", "10010")));
}

TEST(small) {
    CHECK_INT(1, maximal_square(CGRID(2, "01", "10")));
    CHECK_INT(0, maximal_square(CGRID(1, "0")));
}

TEST(full) {
    CHECK_INT(9, maximal_square(CGRID(3, "111", "111", "111")));
}
