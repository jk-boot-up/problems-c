//// h
/* Returns the smallest t for which cells of height at most t join the top left to the bottom right corner. */
int swim_in_water(int n, int grid[n][n]);
//// v1
static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

/* Returns whether the goal can be reached at this time; seen and stack have room for all cells. */
static bool reaches(int n, int grid[n][n], int time, bool *seen, int *stack) {
    memset(seen, 0, (size_t)(n * n) * sizeof *seen);
    int size = 0;
    seen[0] = true;
    stack[size++] = 0;
    while (size > 0) {
        int cell = stack[--size];
        if (cell == n * n - 1) return true;
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == n || c == n || grid[r][c] > time || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            stack[size++] = r * n + c;
        }
    }
    return false;
}

int swim_in_water(int n, int grid[n][n]) {
    bool *seen = xmalloc((size_t)(n * n) * sizeof *seen);
    int *stack = xmalloc((size_t)(n * n) * sizeof *stack);
    int time = imax(grid[0][0], grid[n - 1][n - 1]);
    while (!reaches(n, grid, time, seen, stack)) time++;
    free(seen);
    free(stack);
    return time;
}
//// v2
static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int swim_in_water(int n, int grid[n][n]) {
    int cells = n * n, result = -1;
    int *cell_at = xmalloc((size_t)cells * sizeof *cell_at); /* the cell with a certain height */
    int *parent = xmalloc((size_t)cells * sizeof *parent);
    for (int i = 0; i < cells; i++) {
        cell_at[grid[i / n][i % n]] = i;
        parent[i] = i;
    }
    for (int time = 0; time < cells && result < 0; time++) {
        int r = cell_at[time] / n, c = cell_at[time] % n;
        for (int d = 0; d < 4; d++) {
            int a = r + DIRS[d][0], b = c + DIRS[d][1];
            if (a < 0 || b < 0 || a == n || b == n || grid[a][b] > time) continue;
            parent[find(parent, a * n + b)] = find(parent, r * n + c);
        }
        if (find(parent, 0) == find(parent, cells - 1)) result = time;
    }
    free(cell_at);
    free(parent);
    return result;
}
//// v3
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int swim_in_water(int n, int grid[n][n]) {
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    Heap heap = {0}; /* highest cell on the way -> the cell reached, as r * n + c */
    heap_push(&heap, grid[0][0], 0, 0);
    seen[0] = true;
    HeapItem cur = heap_pop(&heap);
    while (cur.value != n * n - 1) {
        for (int d = 0; d < 4; d++) {
            int r = (int)cur.value / n + DIRS[d][0], c = (int)cur.value % n + DIRS[d][1];
            if (r < 0 || r >= n || c < 0 || c >= n || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            heap_push(&heap, lmax(cur.key, grid[r][c]), 0, r * n + c);
        }
        cur = heap_pop(&heap);
    }
    free(seen);
    heap_free(&heap);
    return (int)cur.key;
}
//// test
TEST(examples) {
    int small[][2] = {{0, 2}, {1, 3}};
    CHECK_INT(3, swim_in_water(2, small));
    int spiral[][5] = {{0, 1, 2, 3, 4}, {24, 23, 22, 21, 5}, {12, 13, 14, 15, 16}, {11, 17, 18, 19, 20}, {10, 9, 8, 7, 6}};
    CHECK_INT(16, swim_in_water(5, spiral));
}
