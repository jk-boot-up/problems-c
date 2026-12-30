//// h
/*
 * The effort of a way is the largest difference of heights (1 to 1,000,000) between two neighbouring cells on it. Returns
 * the smallest effort of a way from the top left to the bottom right cell.
 */
int minimum_effort_path(int m, int n, int heights[m][n]);
//// v1
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Returns whether the last cell can be reached without a difference above limit. */
static bool reaches(int m, int n, int h[m][n], int limit) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack), size = 0;
    seen[0] = true;
    stack[size++] = 0;
    while (size > 0) {
        int cell = stack[--size], row = cell / n, column = cell % n;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = column + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || seen[r * n + c]) continue;
            if (abs(h[r][c] - h[row][column]) > limit) continue;
            seen[r * n + c] = true;
            stack[size++] = r * n + c;
        }
    }
    bool result = seen[m * n - 1];
    free(seen);
    free(stack);
    return result;
}

int minimum_effort_path(int m, int n, int heights[m][n]) {
    int lo = 0, hi = 1000000;
    while (lo < hi) {
        int limit = lo + (hi - lo) / 2;
        if (reaches(m, n, heights, limit)) hi = limit; else lo = limit + 1;
    }
    return lo;
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int minimum_effort_path(int m, int n, int heights[m][n]) {
    int *effort = xmalloc((size_t)(m * n) * sizeof *effort), result = 0;
    for (int i = 0; i < m * n; i++) effort[i] = INT_MAX;
    effort[0] = 0;
    Heap heap = {0}; /* effort and cell */
    heap_push(&heap, 0, 0, 0);
    while (heap.len > 0) {
        HeapItem top = heap_pop(&heap);
        int e = (int)top.key, cell = (int)top.value, row = cell / n, column = cell % n;
        if (e > effort[cell]) continue; /* a better way was found later */
        if (cell == m * n - 1) {
            result = e;
            break;
        }
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = column + DIRS[d][1];
            if (r < 0 || c < 0 || r >= m || c >= n) continue;
            int next = imax(e, abs(heights[r][c] - heights[row][column]));
            if (next >= effort[r * n + c]) continue;
            effort[r * n + c] = next;
            heap_push(&heap, next, 0, r * n + c);
        }
    }
    free(effort);
    heap_free(&heap);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(2, minimum_effort_path(GRID(3, {1, 2, 2}, {3, 8, 2}, {5, 3, 5})));
    CHECK_INT(1, minimum_effort_path(GRID(3, {1, 2, 3}, {3, 8, 4}, {5, 3, 5})));
    CHECK_INT(0, minimum_effort_path(GRID(5, {1, 2, 1, 1, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 1, 1, 2, 1})));
    CHECK_INT(0, minimum_effort_path(GRID(1, {5})));
}
