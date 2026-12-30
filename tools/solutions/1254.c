//// h
/* Returns the number of islands of land (0) that do not touch the border of the grid. The grid is the same afterwards. */
int closed_island(int m, int n, int grid[m][n]);
//// v1
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Turns the island at this cell into water; stack has room for all cells. */
static void sink(int m, int n, int g[m][n], int start, int *stack) {
    int size = 0;
    g[start / n][start % n] = 1;
    stack[size++] = start;
    while (size > 0) {
        int cell = stack[--size];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r >= m || c >= n || g[r][c] != 0) continue;
            g[r][c] = 1;
            stack[size++] = r * n + c;
        }
    }
}

int closed_island(int m, int n, int grid[m][n]) {
    int (*g)[n] = xmalloc((size_t)m * sizeof *g), *stack = xmalloc((size_t)(m * n) * sizeof *stack), count = 0;
    memcpy(g, grid, (size_t)m * sizeof *g);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            bool border = r == 0 || c == 0 || r == m - 1 || c == n - 1;
            if (border && g[r][c] == 0) sink(m, n, g, r * n + c, stack);
        }
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (g[r][c] != 0) continue;
            count++;
            sink(m, n, g, r * n + c, stack);
        }
    }
    free(g);
    free(stack);
    return count;
}
//// v2
/* Visits the island at this cell and returns false if the way leads out of the grid. */
static bool enclosed(int m, int n, int grid[m][n], int r, int c) {
    if (r < 0 || c < 0 || r == m || c == n) return false;
    if (grid[r][c] != 0) return true;
    grid[r][c] = 2; /* visited */
    bool down = enclosed(m, n, grid, r + 1, c), up = enclosed(m, n, grid, r - 1, c); /* always visit all sides */
    bool right = enclosed(m, n, grid, r, c + 1), left = enclosed(m, n, grid, r, c - 1);
    return down && up && right && left;
}

int closed_island(int m, int n, int grid[m][n]) {
    int closed = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) closed += grid[r][c] == 0 && enclosed(m, n, grid, r, c);
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) grid[r][c] %= 2; /* visited land becomes 0 again */
    }
    return closed;
}
//// test
TEST(examples) {
    CHECK_INT(2, closed_island(GRID(8, {1, 1, 1, 1, 1, 1, 1, 0}, {1, 0, 0, 0, 0, 1, 1, 0}, {1, 0, 1, 0, 1, 1, 1, 0},
                                    {1, 0, 0, 0, 0, 1, 0, 1}, {1, 1, 1, 1, 1, 1, 1, 0})));
    CHECK_INT(1, closed_island(GRID(5, {0, 0, 1, 0, 0}, {0, 1, 0, 1, 0}, {0, 1, 1, 1, 0})));
    CHECK_INT(2, closed_island(GRID(7, {1, 1, 1, 1, 1, 1, 1}, {1, 0, 0, 0, 0, 0, 1}, {1, 0, 1, 1, 1, 0, 1}, {1, 0, 1, 0, 1, 0, 1},
                                    {1, 0, 1, 1, 1, 0, 1}, {1, 0, 0, 0, 0, 0, 1}, {1, 1, 1, 1, 1, 1, 1})));
}
