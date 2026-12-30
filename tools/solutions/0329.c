//// h
/* Returns the number of cells on the longest path over side by side cells whose values always rise. */
int longest_increasing_path(int m, int n, int matrix[m][n]);
//// v1
static int longest(int m, int n, int matrix[m][n], int r, int c, long long previous) {
    if (r < 0 || c < 0 || r == m || c == n || matrix[r][c] <= previous) return 0;
    int value = matrix[r][c];
    int vertical = imax(longest(m, n, matrix, r - 1, c, value), longest(m, n, matrix, r + 1, c, value));
    int horizontal = imax(longest(m, n, matrix, r, c - 1, value), longest(m, n, matrix, r, c + 1, value));
    return 1 + imax(vertical, horizontal);
}

int longest_increasing_path(int m, int n, int matrix[m][n]) {
    int best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) best = imax(best, longest(m, n, matrix, r, c, LLONG_MIN));
    }
    return best;
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

static int dfs(int m, int n, int g[m][n], int memo[m][n], int r, int c) {
    if (memo[r][c] != 0) return memo[r][c];
    int best = 1;
    for (int d = 0; d < 4; d++) {
        int nr = r + DIRS[d][0], nc = c + DIRS[d][1];
        if (nr >= 0 && nr < m && nc >= 0 && nc < n && g[nr][nc] > g[r][c]) {
            best = imax(best, 1 + dfs(m, n, g, memo, nr, nc));
        }
    }
    return memo[r][c] = best;
}

int longest_increasing_path(int m, int n, int matrix[m][n]) {
    int best = 0;
    int (*memo)[n] = xcalloc((size_t)m, sizeof *memo);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) best = imax(best, dfs(m, n, matrix, memo, r, c));
    }
    free(memo);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(4, longest_increasing_path(GRID(3, {9, 9, 4}, {6, 6, 8}, {2, 1, 1})));
    CHECK_INT(4, longest_increasing_path(GRID(3, {3, 4, 5}, {3, 2, 6}, {2, 2, 1})));
    CHECK_INT(1, longest_increasing_path(GRID(1, {1})));
}
