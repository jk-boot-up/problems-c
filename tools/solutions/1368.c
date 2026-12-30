//// h
/*
 * Each cell holds an arrow: 1 right, 2 left, 3 down, 4 up. Returns the fewest arrows to change until they lead from the top
 * left to the bottom right cell.
 */
int min_cost(int m, int n, int grid[m][n]);
//// v1
int min_cost(int m, int n, int grid[m][n]) {
    static const int MOVES[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    bool *done = xcalloc((size_t)(m * n), sizeof *done);
    Heap heap = {0}; /* cost and cell */
    HeapItem item = {0};
    heap_push(&heap, 0, 0, 0);
    while ((item = heap_pop(&heap)).value != m * n - 1) {
        int row = (int)item.value / n, col = (int)item.value % n;
        if (done[item.value]) continue;
        done[item.value] = true;
        for (int d = 0; d < 4; d++) {
            int r = row + MOVES[d][0], c = col + MOVES[d][1];
            if (r < 0 || c < 0 || r == m || c == n || done[r * n + c]) continue;
            heap_push(&heap, item.key + (grid[row][col] != d + 1), 0, r * n + c);
        }
    }
    free(done);
    heap_free(&heap);
    return (int)item.key;
}
//// v2
int min_cost(int m, int n, int grid[m][n]) {
    static const int MOVES[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int cells = m * n, *cost = xmalloc((size_t)cells * sizeof *cost);
    int *deque = xmalloc((4 * (size_t)cells + 2) * sizeof *deque); /* each cell enters at most twice; starts in the middle */
    int head = 2 * cells, tail = head;
    for (int i = 0; i < cells; i++) cost[i] = INT_MAX;
    cost[0] = 0;
    deque[tail++] = 0;
    while (head < tail) {
        int cell = deque[head++], row = cell / n, col = cell % n;
        for (int d = 0; d < 4; d++) {
            int r = row + MOVES[d][0], c = col + MOVES[d][1];
            if (r < 0 || c < 0 || r == m || c == n) continue;
            int step = grid[row][col] == d + 1 ? 0 : 1, to = r * n + c;
            if (cost[cell] + step >= cost[to]) continue;
            cost[to] = cost[cell] + step;
            if (step == 0) deque[--head] = to;
            else deque[tail++] = to;
        }
    }
    int result = cost[cells - 1];
    free(cost);
    free(deque);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(3, min_cost(GRID(4, {1, 1, 1, 1}, {2, 2, 2, 2}, {1, 1, 1, 1}, {2, 2, 2, 2})));
    CHECK_INT(0, min_cost(GRID(3, {1, 1, 3}, {3, 2, 2}, {1, 1, 4})));
    CHECK_INT(1, min_cost(GRID(2, {1, 2}, {4, 3})));
    CHECK_INT(0, min_cost(GRID(1, {4})));
}

TEST(large_grid) {
    enum { SIZE = 40 };
    int grid[SIZE][SIZE];
    unsigned seed = 2;
    for (int i = 0; i < SIZE * SIZE; i++) {
        seed = seed * 1103515245u + 12345u;
        grid[i / SIZE][i % SIZE] = 1 + (int)(seed / 65536 % 4);
    }
    int cost = min_cost(SIZE, SIZE, grid);
    CHECK(cost > 0 && cost < 2 * SIZE);
}
