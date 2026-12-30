//// h
/*
 * Cells are 0 (empty), 1 (a cherry) or -1 (blocked). Walk from the upper left to the lower right cell, only right and down,
 * and back, only left and up. Returns the most cherries that can be picked, or 0 if there is no way.
 */
int cherry_pickup(int n, int grid[n][n]);
//// v1
enum { NONE = -1000000 };

/* Returns the most cherries both walkers can still collect; the cache holds INT_MIN if this is unknown. */
static int collect(int n, int grid[n][n], int cache[n][n][n], int r1, int c1, int r2) {
    int c2 = r1 + c1 - r2;
    if (r1 == n || c1 == n || r2 == n || c2 == n || grid[r1][c1] < 0 || grid[r2][c2] < 0) return NONE;
    if (r1 == n - 1 && c1 == n - 1) return grid[r1][c1];
    int *known = &cache[r1][c1][r2];
    if (*known != INT_MIN) return *known;
    int down = imax(collect(n, grid, cache, r1 + 1, c1, r2 + 1), collect(n, grid, cache, r1 + 1, c1, r2));
    int right = imax(collect(n, grid, cache, r1, c1 + 1, r2 + 1), collect(n, grid, cache, r1, c1 + 1, r2));
    return *known = imax(down, right) + grid[r1][c1] + (r1 == r2 ? 0 : grid[r2][c2]);
}

int cherry_pickup(int n, int grid[n][n]) {
    int (*cache)[n][n] = xmalloc((size_t)n * sizeof *cache);
    for (int i = 0; i < n * n * n; i++) cache[i / n / n][i / n % n][i % n] = INT_MIN;
    int cherries = collect(n, grid, cache, 0, 0, 0);
    free(cache);
    return imax(0, cherries);
}
//// v2
enum { NONE = -1000000 };

int cherry_pickup(int n, int grid[n][n]) {
    size_t size = (size_t)n * sizeof(int[n]);
    int (*dp)[n] = xmalloc(size), (*next)[n] = xmalloc(size); /* by the rows a <= b of both walkers */
    for (int i = 0; i < n * n; i++) dp[i / n][i % n] = NONE;
    dp[0][0] = grid[0][0];
    for (int t = 1; t <= 2 * n - 2; t++) {
        for (int i = 0; i < n * n; i++) next[i / n][i % n] = NONE;
        for (int a = imax(0, t - n + 1); a <= imin(n - 1, t); a++) {
            for (int b = a; b <= imin(n - 1, t); b++) {
                int ga = grid[a][t - a], gb = grid[b][t - b];
                if (ga < 0 || gb < 0) continue;
                int best = dp[a][b];
                if (a > 0) best = imax(best, imax(dp[a - 1][b], dp[a - 1][b - 1]));
                if (b > a) best = imax(best, dp[a][b - 1]);
                next[a][b] = best + (a == b ? ga : ga + gb);
            }
        }
        memcpy(dp, next, size);
    }
    int cherries = dp[n - 1][n - 1];
    free(dp);
    free(next);
    return imax(0, cherries);
}
//// test
TEST(examples) {
    int a[][3] = {{0, 1, -1}, {1, 0, -1}, {1, 1, 1}}, b[][3] = {{1, 1, -1}, {1, -1, 1}, {-1, 1, 1}}, c[][1] = {{1}};
    int d[][7] = {{1, 1, 1, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 1}, {1, 0, 0, 1, 0, 0, 0},
                  {0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 1, 1, 1}};
    CHECK_INT(5, cherry_pickup(3, a));
    CHECK_INT(0, cherry_pickup(3, b));
    CHECK_INT(1, cherry_pickup(1, c));
    CHECK_INT(15, cherry_pickup(7, d));
}
