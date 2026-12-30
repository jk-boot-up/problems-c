//// h
/*
 * A path starts at any cell, goes left, right, up or down, and enters neither a cell with 0 nor a cell twice. Returns the
 * largest possible sum. The grid (at most 25 cells with gold) is the same afterwards.
 */
int get_maximum_gold(int m, int n, int grid[m][n]);
//// v1
static int dfs(int m, int n, int g[m][n], int r, int c) {
    if (r < 0 || c < 0 || r >= m || c >= n || g[r][c] == 0) return 0;
    int gold = g[r][c];
    g[r][c] = 0; /* used */
    int vertical = imax(dfs(m, n, g, r + 1, c), dfs(m, n, g, r - 1, c));
    int horizontal = imax(dfs(m, n, g, r, c + 1), dfs(m, n, g, r, c - 1));
    g[r][c] = gold;
    return gold + imax(vertical, horizontal);
}

int get_maximum_gold(int m, int n, int grid[m][n]) {
    int best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) best = imax(best, dfs(m, n, grid, r, c));
    }
    return best;
}
//// v2
/* Most gold from this cell on; bit i of used belongs to the gold cell with number i. */
static int collect(int m, int n, int grid[m][n], int number[m][n], int r, int c, int used, HashMap *memo) {
    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] == 0) return 0;
    int bit = 1 << number[r][c];
    if (used & bit) return 0;
    long long key = 32LL * used + number[r][c];
    const long long *known = map_find(memo, key);
    if (known) return (int)*known;
    used |= bit;
    int down = collect(m, n, grid, number, r + 1, c, used, memo), up = collect(m, n, grid, number, r - 1, c, used, memo);
    int right = collect(m, n, grid, number, r, c + 1, used, memo), left = collect(m, n, grid, number, r, c - 1, used, memo);
    int gold = grid[r][c] + imax(imax(down, up), imax(right, left));
    map_put(memo, key, gold);
    return gold;
}

int get_maximum_gold(int m, int n, int grid[m][n]) {
    int (*number)[n] = xcalloc((size_t)m, sizeof *number), count = 0, best = 0;
    HashMap memo = {0};
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] > 0) number[r][c] = count++;
        }
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) best = imax(best, collect(m, n, grid, number, r, c, 0, &memo));
    }
    free(number);
    map_free(&memo);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(24, get_maximum_gold(GRID(3, {0, 6, 0}, {5, 8, 7}, {0, 9, 0})));
    CHECK_INT(28, get_maximum_gold(GRID(3, {1, 0, 7}, {2, 0, 6}, {3, 4, 5}, {0, 3, 0}, {9, 0, 20})));
    CHECK_INT(0, get_maximum_gold(GRID(1, {0})));
}

TEST(grid_is_restored) {
    int g[3][3] = {{0, 6, 0}, {5, 8, 7}, {0, 9, 0}};
    get_maximum_gold(3, 3, g);
    CHECK_GRID(g, 0, 6, 0, 5, 8, 7, 0, 9, 0);
}
