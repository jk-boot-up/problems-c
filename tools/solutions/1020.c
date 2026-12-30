//// h
/* Returns the number of land cells (1) from which no way over land leads to the border of the grid. */
int num_enclaves(int m, int n, int grid[m][n]);
//// v1
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int num_enclaves(int m, int n, int grid[m][n]) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack), size = 0, count = 0;
    for (int i = 0; i < m * n; i++) {
        int r = i / n, c = i % n;
        count += grid[r][c];
        if (grid[r][c] == 0 || (r > 0 && c > 0 && r < m - 1 && c < n - 1)) continue;
        seen[i] = true;
        stack[size++] = i;
    }
    while (size > 0) {
        int cell = stack[--size];
        count--; /* not enclosed */
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r >= m || c >= n || grid[r][c] == 0 || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            stack[size++] = r * n + c;
        }
    }
    free(seen);
    free(stack);
    return count;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

static void join(int *parent, int a, int b) { parent[find(parent, a)] = find(parent, b); }

int num_enclaves(int m, int n, int grid[m][n]) {
    int outside = m * n, enclosed = 0; /* one more node, joined with all land at the border */
    int *parent = xmalloc((size_t)(outside + 1) * sizeof *parent);
    for (int i = 0; i <= outside; i++) parent[i] = i;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 0) continue;
            int cell = r * n + c;
            if (r == 0 || c == 0 || r == m - 1 || c == n - 1) join(parent, cell, outside);
            if (r > 0 && grid[r - 1][c] == 1) join(parent, cell, cell - n);
            if (c > 0 && grid[r][c - 1] == 1) join(parent, cell, cell - 1);
        }
    }
    for (int i = 0; i < outside; i++) enclosed += grid[i / n][i % n] == 1 && find(parent, i) != find(parent, outside);
    free(parent);
    return enclosed;
}
//// test
TEST(examples) {
    CHECK_INT(3, num_enclaves(GRID(4, {0, 0, 0, 0}, {1, 0, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0})));
    CHECK_INT(0, num_enclaves(GRID(4, {0, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0})));
    CHECK_INT(0, num_enclaves(GRID(1, {1})));
    CHECK_INT(1, num_enclaves(GRID(3, {0, 0, 0}, {0, 1, 0}, {0, 0, 0})));
}
