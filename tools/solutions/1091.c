//// h
/*
 * Returns the number of cells on the shortest way over cells with 0 from the top left to the bottom right corner, or -1.
 * Steps go to all 8 neighbours.
 */
int shortest_path_binary_matrix(int n, int grid[n][n]);
//// v1
int shortest_path_binary_matrix(int n, int grid[n][n]) {
    if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) return -1;
    int *dist = xcalloc((size_t)(n * n), sizeof *dist); /* 0 = not reached yet */
    int *queue = xmalloc((size_t)(n * n) * sizeof *queue), head = 0, tail = 0;
    dist[0] = 1;
    queue[tail++] = 0;
    while (head < tail && dist[n * n - 1] == 0) {
        int cell = queue[head++], row = cell / n, column = cell % n;
        for (int r = imax(0, row - 1); r <= imin(n - 1, row + 1); r++) {
            for (int c = imax(0, column - 1); c <= imin(n - 1, column + 1); c++) {
                if (grid[r][c] == 1 || dist[r * n + c] != 0) continue;
                dist[r * n + c] = dist[cell] + 1;
                queue[tail++] = r * n + c;
            }
        }
    }
    int result = dist[n * n - 1] == 0 ? -1 : dist[n * n - 1];
    free(dist);
    free(queue);
    return result;
}
//// v2
int shortest_path_binary_matrix(int n, int grid[n][n]) {
    if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) return -1;
    int *length = xcalloc((size_t)(n * n), sizeof *length), result = -1; /* best way to each cell so far, or 0 */
    Heap heap = {0}; /* the length so far plus the fewest steps that are still needed; the length; the cell */
    length[0] = 1;
    heap_push(&heap, n, 1, 0);
    while (heap.len > 0 && result < 0) {
        HeapItem top = heap_pop(&heap);
        int cell = (int)top.value, steps = (int)top.key2, row = cell / n, column = cell % n;
        if (cell == n * n - 1) result = steps;
        if (steps > length[cell]) continue; /* a better way was found later */
        for (int r = imax(0, row - 1); r <= imin(n - 1, row + 1); r++) {
            for (int c = imax(0, column - 1); c <= imin(n - 1, column + 1); c++) {
                int *best = &length[r * n + c];
                if (grid[r][c] == 1 || (*best > 0 && *best <= steps + 1)) continue;
                *best = steps + 1;
                heap_push(&heap, steps + 1 + imax(n - 1 - r, n - 1 - c), steps + 1, r * n + c);
            }
        }
    }
    free(length);
    heap_free(&heap);
    return result;
}
//// test
TEST(examples) {
    int one[2][2] = {{0, 1}, {1, 0}}, two[3][3] = {{0, 0, 0}, {1, 1, 0}, {1, 1, 0}}, three[3][3] = {{1, 0, 0}, {1, 1, 0}, {1, 1, 0}};
    int four[1][1] = {{0}}, five[2][2] = {{0, 1}, {1, 1}};
    CHECK_INT(2, shortest_path_binary_matrix(2, one));
    CHECK_INT(4, shortest_path_binary_matrix(3, two));
    CHECK_INT(-1, shortest_path_binary_matrix(3, three));
    CHECK_INT(1, shortest_path_binary_matrix(1, four));
    CHECK_INT(-1, shortest_path_binary_matrix(2, five));
}
