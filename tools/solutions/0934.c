//// h
/* The grid holds exactly two islands of 1. Returns how many 0 must become 1 to join them. */
int shortest_bridge(int n, int grid[n][n]);
//// v1
/* Adds the cells of the island at (r, c) that are not seen yet. */
static void collect(int n, int grid[n][n], bool *seen, int r, int c, int *cells, int *size) {
    if (r < 0 || c < 0 || r == n || c == n || grid[r][c] == 0 || seen[r * n + c]) return;
    seen[r * n + c] = true;
    cells[(*size)++] = r * n + c;
    collect(n, grid, seen, r + 1, c, cells, size);
    collect(n, grid, seen, r - 1, c, cells, size);
    collect(n, grid, seen, r, c + 1, cells, size);
    collect(n, grid, seen, r, c - 1, cells, size);
}

int shortest_bridge(int n, int grid[n][n]) {
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    int *cells = xmalloc((size_t)(n * n) * sizeof *cells), size = 0, first = 0, best = INT_MAX;
    for (int i = 0; i < n * n; i++) {
        collect(n, grid, seen, i / n, i % n, cells, &size);
        if (first == 0) first = size; /* the cells of the first island come first */
    }
    for (int a = 0; a < first; a++) {
        for (int b = first; b < size; b++) {
            int rows = abs(cells[a] / n - cells[b] / n), columns = abs(cells[a] % n - cells[b] % n);
            best = imin(best, rows + columns - 1);
        }
    }
    free(seen);
    free(cells);
    return best;
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Marks the island at (r, c) and puts its cells in the queue. */
static void fill(int n, int grid[n][n], bool *seen, int r, int c, int *queue, int *tail) {
    if (r < 0 || c < 0 || r == n || c == n || grid[r][c] == 0 || seen[r * n + c]) return;
    seen[r * n + c] = true;
    queue[(*tail)++] = r * n + c;
    for (int d = 0; d < 4; d++) fill(n, grid, seen, r + DIRS[d][0], c + DIRS[d][1], queue, tail);
}

int shortest_bridge(int n, int grid[n][n]) {
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    int *queue = xmalloc((size_t)(n * n) * sizeof *queue), head = 0, tail = 0, result = -1;
    for (int i = 0; i < n * n && tail == 0; i++) fill(n, grid, seen, i / n, i % n, queue, &tail);
    for (int flips = 0; head < tail && result < 0; flips++) {
        for (int level_end = tail; head < level_end && result < 0; head++) {
            for (int d = 0; d < 4; d++) {
                int r = queue[head] / n + DIRS[d][0], c = queue[head] % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == n || c == n || seen[r * n + c]) continue;
                if (grid[r][c] == 1) result = flips;
                seen[r * n + c] = true;
                queue[tail++] = r * n + c;
            }
        }
    }
    free(seen);
    free(queue);
    return result;
}
//// test
TEST(examples) {
    int one[2][2] = {{0, 1}, {1, 0}}, two[3][3] = {{0, 1, 0}, {0, 0, 0}, {0, 0, 1}};
    int three[5][5] = {{1, 1, 1, 1, 1}, {1, 0, 0, 0, 1}, {1, 0, 1, 0, 1}, {1, 0, 0, 0, 1}, {1, 1, 1, 1, 1}};
    int four[4][4] = {{1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 1, 0}, {0, 0, 1, 1}};
    CHECK_INT(1, shortest_bridge(2, one));
    CHECK_INT(2, shortest_bridge(3, two));
    CHECK_INT(1, shortest_bridge(5, three));
    CHECK_INT(3, shortest_bridge(4, four));
}
