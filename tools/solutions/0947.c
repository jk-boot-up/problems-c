//// h
/* A stone {x, y} can be removed if another one shares its row or column. Returns how many of the n stones can go at most. */
int remove_stones(int (*stones)[2], int n);
//// v1
static void visit(int (*stones)[2], int n, int i, bool *seen) {
    seen[i] = true;
    for (int j = 0; j < n; j++) {
        bool linked = stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1];
        if (linked && !seen[j]) visit(stones, n, j, seen);
    }
}

int remove_stones(int (*stones)[2], int n) {
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int groups = 0;
    for (int i = 0; i < n; i++) {
        if (seen[i]) continue;
        groups++;
        visit(stones, n, i, seen);
    }
    free(seen);
    return n - groups; /* one stone of each group stays */
}
//// v2
static long long find(HashMap *parent, long long x, int *groups) {
    if (!map_has(parent, x)) {
        map_put(parent, x, x);
        ++*groups;
    }
    for (long long above; (above = map_get(parent, x, x)) != x; x = above) {
        map_put(parent, x, map_get(parent, above, above)); /* shortens the way for later calls */
    }
    return x;
}

int remove_stones(int (*stones)[2], int n) {
    HashMap parent = {0};
    int groups = 0;
    for (int i = 0; i < n; i++) {
        long long row = find(&parent, stones[i][0], &groups);
        long long column = find(&parent, ~stones[i][1], &groups); /* negative, so never equal to a row */
        if (row == column) continue;
        map_put(&parent, row, column);
        groups--;
    }
    map_free(&parent);
    return n - groups;
}
//// test
TEST(examples) {
    CHECK_INT(5, remove_stones(ROWS(2, {0, 0}, {0, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 2})));
    CHECK_INT(3, remove_stones(ROWS(2, {0, 0}, {0, 2}, {1, 1}, {2, 0}, {2, 2})));
    CHECK_INT(0, remove_stones(ROWS(2, {0, 0})));
    CHECK_INT(1, remove_stones(ROWS(2, {5000, 1}, {5000, 9999})));
}
