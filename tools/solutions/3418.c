//// h
/*
 * A robot goes from the upper left to the lower right cell, only right and down, and gets the coins of each cell; negative
 * numbers are robbers, and two of them can be ignored. Returns the largest possible profit, which can be negative.
 */
int maximum_amount(int m, int n, int coins[m][n]);
//// v1
/* Returns the largest profit from the cell on if left robbers can still be ignored; memo holds INT_MIN if unknown. */
static int profit(int m, int n, int coins[m][n], int memo[m][n][3], int r, int c, int left) {
    if (r == m || c == n) return INT_MIN / 2;
    if (memo[r][c][left] != INT_MIN) return memo[r][c][left];
    int rest = imax(profit(m, n, coins, memo, r + 1, c, left), profit(m, n, coins, memo, r, c + 1, left));
    bool goal = r == m - 1 && c == n - 1;
    int best = coins[r][c] + (goal ? 0 : rest);
    if (coins[r][c] < 0 && left > 0) {
        rest = imax(profit(m, n, coins, memo, r + 1, c, left - 1), profit(m, n, coins, memo, r, c + 1, left - 1));
        best = imax(best, goal ? 0 : rest);
    }
    return memo[r][c][left] = best;
}

int maximum_amount(int m, int n, int coins[m][n]) {
    int (*memo)[n][3] = xmalloc((size_t)m * sizeof *memo);
    for (int i = 0; i < m * n * 3; i++) memo[i / 3 / n][i / 3 % n][i % 3] = INT_MIN;
    int result = profit(m, n, coins, memo, 0, 0, 2);
    free(memo);
    return result;
}
//// v2
int maximum_amount(int m, int n, int coins[m][n]) {
    int (*best)[3] = xmalloc(((size_t)n + 1) * sizeof *best); /* best[0]: border on the left */
    for (int c = 0; c <= n; c++) {
        for (int k = 0; k < 3; k++) best[c][k] = c == 1 ? 0 : INT_MIN / 2; /* the first cell needs a predecessor */
    }
    for (int r = 0; r < m; r++) {
        for (int c = 1; c <= n; c++) {
            for (int k = 2; k >= 0; k--) {
                int value = imax(best[c][k], best[c - 1][k]) + coins[r][c - 1];
                if (k > 0) value = imax(value, imax(best[c][k - 1], best[c - 1][k - 1]));
                best[c][k] = value;
            }
        }
    }
    int result = best[n][2];
    free(best);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(8, maximum_amount(GRID(3, {0, 1, -1}, {1, -2, 3}, {2, -3, 4})));
    CHECK_INT(40, maximum_amount(GRID(3, {10, 10, 10}, {10, 10, 10})));
    CHECK_INT(0, maximum_amount(GRID(1, {-5})));
    CHECK_INT(-3, maximum_amount(GRID(3, {-5, -3, -4})));
}
