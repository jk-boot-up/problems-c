//// h
/*
 * Two robots start in the upper corners and move down one row per step, straight or diagonally. Each cell gives its cherries
 * once. Returns the largest number they can collect together.
 */
int cherry_pickup(int m, int n, int grid[m][n]);
//// v1
/* Returns the most cherries from row r on with the robots in columns a and b; memo holds known results plus 1. */
static int collect(int m, int n, int grid[m][n], int memo[m][n][n], int r, int a, int b) {
    if (r == m) return 0;
    if (a < 0 || b < 0 || a == n || b == n) return -1; /* outside: worse than any valid way */
    if (memo[r][a][b] > 0) return memo[r][a][b] - 1;
    int below = 0;
    for (int p = a - 1; p <= a + 1; p++) {
        for (int q = b - 1; q <= b + 1; q++) below = imax(below, collect(m, n, grid, memo, r + 1, p, q));
    }
    int cherries = below + grid[r][a] + (a == b ? 0 : grid[r][b]);
    memo[r][a][b] = cherries + 1;
    return cherries;
}

int cherry_pickup(int m, int n, int grid[m][n]) {
    int (*memo)[n][n] = xcalloc((size_t)m, sizeof *memo);
    int result = collect(m, n, grid, memo, 0, 0, n - 1);
    free(memo);
    return result;
}
//// v2
int cherry_pickup(int m, int n, int grid[m][n]) {
    int (*best)[n] = xmalloc((size_t)n * sizeof *best), (*next)[n] = xmalloc((size_t)n * sizeof *next), max = 0;
    for (int i = 0; i < n * n; i++) best[i / n][i % n] = -1; /* not reachable */
    best[0][n - 1] = grid[0][0] + grid[0][n - 1];
    for (int r = 1; r < m; r++) {
        for (int a = 0; a < n; a++) {
            for (int b = 0; b < n; b++) {
                next[a][b] = -1;
                if (a > b) continue;
                for (int p = imax(0, a - 1); p <= imin(n - 1, a + 1); p++) {
                    for (int q = imax(0, b - 1); q <= imin(n - 1, b + 1); q++) next[a][b] = imax(next[a][b], best[p][q]);
                }
                if (next[a][b] >= 0) next[a][b] += a == b ? grid[r][a] : grid[r][a] + grid[r][b];
            }
        }
        memcpy(best, next, (size_t)n * sizeof *best);
    }
    for (int i = 0; i < n * n; i++) max = imax(max, best[i / n][i % n]);
    free(best);
    free(next);
    return max;
}
//// test
TEST(examples) {
    CHECK_INT(24, cherry_pickup(GRID(3, {3, 1, 1}, {2, 5, 1}, {1, 5, 5}, {2, 1, 1})));
    CHECK_INT(28, cherry_pickup(GRID(7, {1, 0, 0, 0, 0, 0, 1}, {2, 0, 0, 0, 0, 3, 0}, {2, 0, 9, 0, 0, 0, 0},
                                     {0, 3, 0, 5, 4, 0, 0}, {1, 0, 2, 3, 0, 0, 6})));
    CHECK_INT(2, cherry_pickup(GRID(2, {1, 1}, {0, 0})));
}
