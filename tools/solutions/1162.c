//// h
/*
 * Returns the largest distance (steps left, right, up, down) of a water cell (0) to its nearest land cell (1), or -1 if
 * there is only water or only land.
 */
int max_distance(int n, int grid[n][n]);
//// v1
int max_distance(int n, int grid[n][n]) {
    int *land = xmalloc((size_t)(n * n) * sizeof *land), size = 0, best = -1;
    for (int i = 0; i < n * n; i++) {
        if (grid[i / n][i % n] == 1) land[size++] = i;
    }
    for (int r = 0; r < n && size > 0; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 1) continue;
            int nearest = INT_MAX;
            for (int i = 0; i < size; i++) nearest = imin(nearest, abs(land[i] / n - r) + abs(land[i] % n - c));
            best = imax(best, nearest);
        }
    }
    free(land);
    return best;
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int max_distance(int n, int grid[n][n]) {
    int *dist = xmalloc((size_t)(n * n) * sizeof *dist), *queue = xmalloc((size_t)(n * n) * sizeof *queue);
    int head = 0, tail = 0, best = 0;
    for (int i = 0; i < n * n; i++) {
        bool land = grid[i / n][i % n] == 1;
        dist[i] = land ? 0 : -1;
        if (land) queue[tail++] = i;
    }
    while (head < tail) {
        int cell = queue[head++];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r >= n || c >= n || dist[r * n + c] != -1) continue;
            dist[r * n + c] = dist[cell] + 1;
            best = dist[cell] + 1; /* distances never fall */
            queue[tail++] = r * n + c;
        }
    }
    free(dist);
    free(queue);
    return best == 0 ? -1 : best;
}
//// v3
int max_distance(int n, int grid[n][n]) {
    int far = 2 * n, best = 0;
    int (*d)[n + 2] = xmalloc((size_t)(n + 2) * sizeof *d); /* with a border around the grid */
    for (int r = 0; r < n + 2; r++) {
        for (int c = 0; c < n + 2; c++) d[r][c] = far;
    }
    for (int r = 1; r <= n; r++) {
        for (int c = 1; c <= n; c++) d[r][c] = grid[r - 1][c - 1] == 1 ? 0 : 1 + imin(d[r - 1][c], d[r][c - 1]);
    }
    for (int r = n; r >= 1; r--) {
        for (int c = n; c >= 1; c--) {
            d[r][c] = imin(d[r][c], 1 + imin(d[r + 1][c], d[r][c + 1]));
            best = imax(best, d[r][c]);
        }
    }
    free(d);
    return best == 0 || best >= far ? -1 : best;
}
//// test
TEST(examples) {
    int one[3][3] = {{1, 0, 1}, {0, 0, 0}, {1, 0, 1}}, two[3][3] = {{1, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int land[2][2] = {{1, 1}, {1, 1}}, water[2][2] = {{0, 0}, {0, 0}};
    CHECK_INT(2, max_distance(3, one));
    CHECK_INT(4, max_distance(3, two));
    CHECK_INT(-1, max_distance(2, land));
    CHECK_INT(-1, max_distance(2, water));
}
