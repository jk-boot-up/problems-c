//// h
/* Writes to d the distance (in steps up, down, left and right) of each cell to the next 0. There is at least one 0. */
void update_matrix(int m, int n, int mat[m][n], int d[m][n]);
//// v1
static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

/* queue and far have room for all cells. */
static int nearest(int m, int n, int mat[m][n], int start, int *queue, int *far) {
    int head = 0, tail = 0;
    for (int i = 0; i < m * n; i++) far[i] = -1; /* not seen */
    far[start] = 0;
    queue[tail++] = start;
    while (true) {
        int cell = queue[head++];
        if (mat[cell / n][cell % n] == 0) return far[cell];
        for (int i = 0; i < 4; i++) {
            int r = cell / n + DIRS[i][0], c = cell % n + DIRS[i][1];
            if (r < 0 || c < 0 || r == m || c == n || far[r * n + c] >= 0) continue;
            far[r * n + c] = far[cell] + 1;
            queue[tail++] = r * n + c;
        }
    }
}

void update_matrix(int m, int n, int mat[m][n], int d[m][n]) {
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue), *far = xmalloc((size_t)(m * n) * sizeof *far);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) d[r][c] = nearest(m, n, mat, r * n + c, queue, far);
    }
    free(queue);
    free(far);
}
//// v2
static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

void update_matrix(int m, int n, int mat[m][n], int d[m][n]) {
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue), tail = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            d[r][c] = mat[r][c] == 0 ? 0 : -1; /* -1: not known yet */
            if (mat[r][c] == 0) queue[tail++] = r * n + c;
        }
    }
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n;
        for (int i = 0; i < 4; i++) {
            int r = row + DIRS[i][0], c = col + DIRS[i][1];
            if (r < 0 || c < 0 || r == m || c == n || d[r][c] >= 0) continue;
            d[r][c] = d[row][col] + 1;
            queue[tail++] = r * n + c;
        }
    }
    free(queue);
}
//// v3
void update_matrix(int m, int n, int mat[m][n], int d[m][n]) {
    for (int r = 0; r < m; r++) { /* zeros above and left */
        for (int c = 0; c < n; c++) {
            d[r][c] = mat[r][c] == 0 ? 0 : m + n;
            if (r > 0) d[r][c] = imin(d[r][c], d[r - 1][c] + 1);
            if (c > 0) d[r][c] = imin(d[r][c], d[r][c - 1] + 1);
        }
    }
    for (int r = m - 1; r >= 0; r--) { /* zeros below and right */
        for (int c = n - 1; c >= 0; c--) {
            if (r < m - 1) d[r][c] = imin(d[r][c], d[r + 1][c] + 1);
            if (c < n - 1) d[r][c] = imin(d[r][c], d[r][c + 1] + 1);
        }
    }
}
//// test
TEST(examples) {
    int d[3][3], row[1][5];
    update_matrix(GRID(3, {0, 0, 0}, {0, 1, 0}, {0, 0, 0}), d);
    CHECK_GRID(d, 0, 0, 0, 0, 1, 0, 0, 0, 0);
    update_matrix(GRID(3, {0, 0, 0}, {0, 1, 0}, {1, 1, 1}), d);
    CHECK_GRID(d, 0, 0, 0, 0, 1, 0, 1, 2, 1);
    update_matrix(GRID(5, {1, 1, 1, 1, 0}), row);
    CHECK_GRID(row, 4, 3, 2, 1, 0);
    update_matrix(GRID(3, {1, 1, 1}, {1, 0, 1}, {1, 1, 1}), d);
    CHECK_GRID(d, 2, 1, 2, 1, 0, 1, 2, 1, 2);
}
