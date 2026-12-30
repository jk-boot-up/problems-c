//// h
/* Returns whether some cells with equal letters form a cycle of side by side cells. */
bool contains_cycle(int m, int n, char grid[m][n + 1]);
//// v1
bool contains_cycle(int m, int n, char grid[m][n + 1]) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen), found = false;
    int (*stack)[2] = xmalloc((size_t)(m * n) * sizeof *stack); /* {cell, the one before it} */
    for (int start = 0; start < m * n && !found; start++) {
        if (seen[start]) continue;
        int size = 0;
        seen[start] = true;
        stack[size][0] = start;
        stack[size++][1] = -1;
        while (size > 0 && !found) {
            int cell = stack[--size][0], before = stack[size][1];
            for (int d = 0; d < 4 && !found; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1], to = r * n + c;
                if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != grid[cell / n][cell % n] || to == before) continue;
                found = seen[to];
                if (found) continue;
                seen[to] = true;
                stack[size][0] = to;
                stack[size++][1] = cell;
            }
        }
    }
    free(seen);
    free(stack);
    return found;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

/* Returns false if both are already connected. */
static bool join(int *parent, int a, int b) {
    a = find(parent, a);
    b = find(parent, b);
    parent[a] = b;
    return a != b;
}

bool contains_cycle(int m, int n, char grid[m][n + 1]) {
    int *parent = xmalloc((size_t)(m * n) * sizeof *parent);
    bool found = false;
    for (int i = 0; i < m * n; i++) parent[i] = i;
    for (int i = 0; i < m * n && !found; i++) {
        int r = i / n, c = i % n;
        if (c + 1 < n && grid[r][c] == grid[r][c + 1] && !join(parent, i, i + 1)) found = true;
        if (r + 1 < m && grid[r][c] == grid[r + 1][c] && !join(parent, i, i + n)) found = true;
    }
    free(parent);
    return found;
}
//// test
TEST(examples) {
    CHECK(contains_cycle(CGRID(4, "aaaa", "abba", "abba", "aaaa")));
    CHECK(contains_cycle(CGRID(4, "ccca", "cdcc", "ccec", "fccc")));
    CHECK(!contains_cycle(CGRID(3, "abb", "bzb", "bba")));
    CHECK(!contains_cycle(CGRID(3, "aaa")));
}
