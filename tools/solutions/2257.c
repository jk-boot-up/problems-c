//// h
/*
 * A guard sees all cells up, down, left and right until the next wall or guard. Returns how many cells of the m x n grid
 * are empty and seen by nobody.
 */
int count_unguarded(int m, int n, int (*guards)[2], int guard_count, int (*walls)[2], int wall_count);
//// v1
enum { EMPTY, SEEN, GUARD, WALL };

int count_unguarded(int m, int n, int (*guards)[2], int guard_count, int (*walls)[2], int wall_count) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    char (*grid)[n] = xcalloc((size_t)m, sizeof *grid);
    int unseen = m * n - guard_count - wall_count;
    for (int i = 0; i < guard_count; i++) grid[guards[i][0]][guards[i][1]] = GUARD;
    for (int i = 0; i < wall_count; i++) grid[walls[i][0]][walls[i][1]] = WALL;
    for (int i = 0; i < 4 * guard_count; i++) {
        int dr = DIRS[i % 4][0], dc = DIRS[i % 4][1], r = guards[i / 4][0] + dr, c = guards[i / 4][1] + dc;
        for (; r >= 0 && c >= 0 && r < m && c < n && grid[r][c] < GUARD; r += dr, c += dc) {
            if (grid[r][c] == EMPTY) unseen--;
            grid[r][c] = SEEN;
        }
    }
    free(grid);
    return unseen;
}
//// v2
enum { EMPTY, SEEN, GUARD, WALL };

/* Goes from (r, c) to the other end of the grid and marks what a guard in this line sees. */
static void sweep(int m, int n, char grid[m][n], int r, int c, int dr, int dc) {
    bool seen = false;
    for (; r >= 0 && c >= 0 && r < m && c < n; r += dr, c += dc) {
        if (grid[r][c] >= GUARD) seen = grid[r][c] == GUARD;
        else if (seen) grid[r][c] = SEEN;
    }
}

int count_unguarded(int m, int n, int (*guards)[2], int guard_count, int (*walls)[2], int wall_count) {
    char (*grid)[n] = xcalloc((size_t)m, sizeof *grid);
    for (int i = 0; i < guard_count; i++) grid[guards[i][0]][guards[i][1]] = GUARD;
    for (int i = 0; i < wall_count; i++) grid[walls[i][0]][walls[i][1]] = WALL;
    for (int r = 0; r < m; r++) {
        sweep(m, n, grid, r, 0, 0, 1);
        sweep(m, n, grid, r, n - 1, 0, -1);
    }
    for (int c = 0; c < n; c++) {
        sweep(m, n, grid, 0, c, 1, 0);
        sweep(m, n, grid, m - 1, c, -1, 0);
    }
    int unseen = 0;
    for (int i = 0; i < m * n; i++) unseen += grid[i / n][i % n] == EMPTY;
    free(grid);
    return unseen;
}
//// test
TEST(examples) {
    CHECK_INT(7, count_unguarded(4, 6, ROWS(2, {0, 0}, {1, 1}, {2, 3}), ROWS(2, {0, 1}, {2, 2}, {1, 4})));
    CHECK_INT(4, count_unguarded(3, 3, ROWS(2, {1, 1}), ROWS(2, {0, 1}, {1, 0}, {2, 1}, {1, 2})));
    CHECK_INT(0, count_unguarded(1, 3, ROWS(2, {0, 1}), NULL, 0));
}
