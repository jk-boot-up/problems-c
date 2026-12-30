//// h
/* Returns the size of the largest island of 1 after changing at most one 0 to 1. The grid is the same afterwards. */
int largest_island(int n, int grid[n][n]);
//// v1
static int count(int n, int g[n][n], int r, int c, bool seen[n][n]) {
    if (r < 0 || c < 0 || r == n || c == n || g[r][c] == 0 || seen[r][c]) return 0;
    seen[r][c] = true;
    return 1 + count(n, g, r + 1, c, seen) + count(n, g, r - 1, c, seen) + count(n, g, r, c + 1, seen) +
           count(n, g, r, c - 1, seen);
}

int largest_island(int n, int grid[n][n]) {
    bool (*seen)[n] = xmalloc((size_t)n * sizeof *seen);
    int best = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 1) continue;
            memset(seen, 0, (size_t)n * sizeof *seen);
            grid[r][c] = 1;
            best = imax(best, count(n, grid, r, c, seen));
            grid[r][c] = 0;
        }
    }
    free(seen);
    return best == 0 ? n * n : best; /* 0: there is only land */
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Writes the number of the island to all its cells and returns its size. */
static int fill(int n, int g[n][n], int r, int c, int id) {
    if (r < 0 || c < 0 || r == n || c == n || g[r][c] != 1) return 0;
    g[r][c] = id;
    return 1 + fill(n, g, r + 1, c, id) + fill(n, g, r - 1, c, id) + fill(n, g, r, c + 1, id) + fill(n, g, r, c - 1, id);
}

int largest_island(int n, int grid[n][n]) {
    int (*g)[n] = xmalloc((size_t)n * sizeof *g), best = 0;
    Vec size = {0}; /* of each island; the numbers start at 2 */
    memcpy(g, grid, (size_t)n * sizeof *g);
    vec_push(&size, 0);
    vec_push(&size, 0);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (g[r][c] != 1) continue;
            vec_push(&size, fill(n, g, r, c, size.len));
            best = imax(best, vec_top(&size));
        }
    }
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (g[r][c] != 0) continue;
            int total = 1, ids[4] = {0};
            for (int d = 0; d < 4; d++) {
                int a = r + DIRS[d][0], b = c + DIRS[d][1];
                ids[d] = a < 0 || b < 0 || a == n || b == n ? 0 : g[a][b];
                bool counted = false;
                for (int k = 0; k < d; k++) counted |= ids[k] == ids[d];
                if (!counted) total += size.data[ids[d]];
            }
            best = imax(best, total);
        }
    }
    free(g);
    vec_free(&size);
    return best;
}
//// test
TEST(examples) {
    int one[2][2] = {{1, 0}, {0, 1}}, two[2][2] = {{1, 1}, {1, 0}}, full[2][2] = {{1, 1}, {1, 1}}, water[1][1] = {{0}};
    int three[3][3] = {{1, 1, 0}, {1, 0, 1}, {0, 1, 0}};
    CHECK_INT(3, largest_island(2, one));
    CHECK_INT(4, largest_island(2, two));
    CHECK_INT(4, largest_island(2, full));
    CHECK_INT(1, largest_island(1, water));
    CHECK_INT(6, largest_island(3, three));
}
