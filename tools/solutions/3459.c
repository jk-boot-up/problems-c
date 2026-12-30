//// h
/*
 * A segment runs diagonally over cells with 1, 2, 0, 2, 0, ... and may turn once by 90 degrees clockwise. Returns the
 * length of the longest one, or 0.
 */
int len_of_v_diagonal(int m, int n, int grid[m][n]);
//// v1
static const int DR[] = {1, 1, -1, -1}, DC[] = {1, -1, -1, 1}; /* clockwise */

/* Returns how many cells behind (r, c) in direction d fit, if the first one has to hold the expected number. */
static int arm(int m, int n, int grid[m][n], int r, int c, int d, int expected) {
    for (int length = 0;; length++, expected = 2 - expected) {
        r += DR[d];
        c += DC[d];
        if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != expected) return length;
    }
}

int len_of_v_diagonal(int m, int n, int grid[m][n]) {
    int best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != 1) continue;
            best = imax(best, 1);
            for (int d = 0; d < 4; d++) {
                int first = arm(m, n, grid, r, c, d, 2);
                for (int k = 1; k <= first; k++) {
                    int second = arm(m, n, grid, r + k * DR[d], c + k * DC[d], (d + 1) % 4, k % 2 == 1 ? 0 : 2);
                    best = imax(best, 1 + imax(first, k + second));
                }
            }
        }
    }
    return best;
}
//// v2
static const int DR[] = {1, 1, -1, -1}, DC[] = {1, -1, -1, 1}; /* clockwise */

/* Returns the length of the longest rest from (r, c) on. The states 0 to 3 are directions before the turn, 4 to 7 after. */
static int go(int m, int n, int grid[m][n], int memo[m][n][8], int r, int c, int expected, int state) {
    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != expected) return 0;
    if (memo[r][c][state] > 0) return memo[r][c][state];
    int d = state % 4, length = go(m, n, grid, memo, r + DR[d], c + DC[d], 2 - expected, state);
    if (state < 4) {
        int e = (d + 1) % 4;
        length = imax(length, go(m, n, grid, memo, r + DR[e], c + DC[e], 2 - expected, e + 4));
    }
    return memo[r][c][state] = 1 + length;
}

int len_of_v_diagonal(int m, int n, int grid[m][n]) {
    int (*memo)[n][8] = xcalloc((size_t)m, sizeof *memo), best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            for (int d = 0; d < 4 && grid[r][c] == 1; d++) {
                best = imax(best, 1 + go(m, n, grid, memo, r + DR[d], c + DC[d], 2, d));
            }
        }
    }
    free(memo);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(5, len_of_v_diagonal(GRID(5, {2, 2, 1, 2, 2}, {2, 0, 2, 2, 0}, {2, 0, 1, 1, 0}, {1, 0, 2, 2, 2},
                                        {2, 0, 0, 2, 2})));
    CHECK_INT(4, len_of_v_diagonal(GRID(5, {2, 2, 2, 2, 2}, {2, 0, 2, 2, 0}, {2, 0, 1, 1, 0}, {1, 0, 2, 2, 2},
                                        {2, 0, 0, 2, 2})));
    CHECK_INT(5, len_of_v_diagonal(GRID(5, {1, 2, 2, 2, 2}, {2, 2, 2, 2, 0}, {2, 0, 0, 0, 0}, {0, 0, 2, 2, 2},
                                        {2, 0, 0, 2, 0})));
    CHECK_INT(1, len_of_v_diagonal(GRID(1, {1})));
    CHECK_INT(0, len_of_v_diagonal(GRID(2, {2, 0})));
}
