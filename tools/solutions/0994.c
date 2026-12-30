//// h
/*
 * 0 is an empty cell, 1 a fresh orange and 2 a rotten one, which spoils its neighbours in a minute. Returns the minutes
 * until no orange is fresh, or -1 if that never happens. The grid is changed.
 */
int oranges_rotting(int m, int n, int grid[m][n]);
//// v1
static bool infect(int m, int n, int grid[m][n], int r, int c, int value) {
    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != 1) return false;
    grid[r][c] = value;
    return true;
}

/* Oranges that rotted in the last minute hold the number `rotten`. */
static bool spread(int m, int n, int grid[m][n], int rotten) {
    bool changed = false;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != rotten) continue;
            changed |= infect(m, n, grid, r - 1, c, rotten + 1);
            changed |= infect(m, n, grid, r + 1, c, rotten + 1);
            changed |= infect(m, n, grid, r, c - 1, rotten + 1);
            changed |= infect(m, n, grid, r, c + 1, rotten + 1);
        }
    }
    return changed;
}

int oranges_rotting(int m, int n, int grid[m][n]) {
    int minutes = 0;
    while (spread(m, n, grid, minutes + 2)) minutes++;
    for (int i = 0; i < m * n; i++) {
        if (grid[i / n][i % n] == 1) return -1;
    }
    return minutes;
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int oranges_rotting(int m, int n, int grid[m][n]) {
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue); /* cells as r * n + c */
    int head = 0, tail = 0, fresh = 0, minutes = 0;
    for (int i = 0; i < m * n; i++) {
        if (grid[i / n][i % n] == 2) queue[tail++] = i;
        else if (grid[i / n][i % n] == 1) fresh++;
    }
    while (fresh > 0 && head < tail) {
        minutes++;
        for (int level_end = tail; head < level_end; head++) {
            for (int d = 0; d < 4; d++) {
                int r = queue[head] / n + DIRS[d][0], c = queue[head] % n + DIRS[d][1];
                if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] != 1) continue;
                grid[r][c] = 2;
                fresh--;
                queue[tail++] = r * n + c;
            }
        }
    }
    free(queue);
    return fresh == 0 ? minutes : -1;
}
//// test
TEST(examples) {
    CHECK_INT(4, oranges_rotting(GRID(3, {2, 1, 1}, {1, 1, 0}, {0, 1, 1})));
    CHECK_INT(-1, oranges_rotting(GRID(3, {2, 1, 1}, {0, 1, 1}, {1, 0, 1})));
    CHECK_INT(0, oranges_rotting(GRID(2, {0, 2})));
}
