//// h
/*
 * The cells with 1 contain thieves. The safeness of a path is its smallest distance (in steps) to a thief. Returns the
 * largest safeness of a path from the top left to the bottom right cell. There is at least one thief.
 */
int maximum_safeness_factor(int n, int grid[n][n]);
//// v1
static bool reaches(int n, int far[n][n], int limit) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    int *stack = xmalloc((size_t)(n * n) * sizeof *stack), size = 0;
    stack[size++] = 0;
    seen[0] = true;
    while (size > 0) {
        int cell = stack[--size];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == n || c == n || seen[r * n + c] || far[r][c] < limit) continue;
            seen[r * n + c] = true;
            stack[size++] = r * n + c;
        }
    }
    bool reached = seen[n * n - 1];
    free(seen);
    free(stack);
    return reached;
}

int maximum_safeness_factor(int n, int grid[n][n]) {
    int (*far)[n] = xmalloc((size_t)n * sizeof *far); /* distance to the next thief */
    for (int r = 0; r < n; r++) { /* thieves above and left */
        for (int c = 0; c < n; c++) {
            far[r][c] = grid[r][c] == 1 ? 0 : 2 * n;
            if (r > 0) far[r][c] = imin(far[r][c], far[r - 1][c] + 1);
            if (c > 0) far[r][c] = imin(far[r][c], far[r][c - 1] + 1);
        }
    }
    for (int r = n - 1; r >= 0; r--) { /* thieves below and right */
        for (int c = n - 1; c >= 0; c--) {
            if (r < n - 1) far[r][c] = imin(far[r][c], far[r + 1][c] + 1);
            if (c < n - 1) far[r][c] = imin(far[r][c], far[r][c + 1] + 1);
        }
    }
    int limit = imin(far[0][0], far[n - 1][n - 1]);
    while (!reaches(n, far, limit)) limit--;
    free(far);
    return limit;
}
//// v2
static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

int maximum_safeness_factor(int n, int grid[n][n]) {
    int (*far)[n] = xmalloc((size_t)n * sizeof *far); /* distance to the next thief */
    int *queue = xmalloc((size_t)(n * n) * sizeof *queue), tail = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            far[r][c] = grid[r][c] == 1 ? 0 : -1;
            if (grid[r][c] == 1) queue[tail++] = r * n + c;
        }
    }
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == n || c == n || far[r][c] >= 0) continue;
            far[r][c] = far[row][col] + 1;
            queue[tail++] = r * n + c;
        }
    }
    Heap heap = {0}; /* the safest cell on top; its number is the value */
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    heap_push(&heap, -far[0][0], 0, 0);
    seen[0] = true;
    int safeness;
    while (true) {
        HeapItem item = heap_pop(&heap);
        int row = (int)item.value / n, col = (int)item.value % n;
        safeness = (int)-item.key;
        if (item.value == n * n - 1) break;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == n || c == n || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            heap_push(&heap, -imin(safeness, far[r][c]), 0, r * n + c);
        }
    }
    heap_free(&heap);
    free(far);
    free(queue);
    free(seen);
    return safeness;
}
//// test
TEST(examples) {
    int one[][3] = {{1, 0, 0}, {0, 0, 0}, {0, 0, 1}};
    CHECK_INT(0, maximum_safeness_factor(3, one));
    int two[][3] = {{0, 0, 1}, {0, 0, 0}, {0, 0, 0}};
    CHECK_INT(2, maximum_safeness_factor(3, two));
    int three[][4] = {{0, 0, 0, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {1, 0, 0, 0}};
    CHECK_INT(2, maximum_safeness_factor(4, three));
    int four[][1] = {{1}};
    CHECK_INT(0, maximum_safeness_factor(1, four));
}
