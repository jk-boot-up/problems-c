//// h
/* is_connected[i][j] is 1 if the cities i and j have a direct road. Returns the number of groups of joined cities. */
int find_circle_num(int n, int is_connected[n][n]);
//// v1
static void visit(int n, int is_connected[n][n], int city, bool *seen) {
    seen[city] = true;
    for (int next = 0; next < n; next++) {
        if (is_connected[city][next] == 1 && !seen[next]) visit(n, is_connected, next, seen);
    }
}

int find_circle_num(int n, int is_connected[n][n]) {
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int provinces = 0;
    for (int city = 0; city < n; city++) {
        if (seen[city]) continue;
        provinces++;
        visit(n, is_connected, city, seen);
    }
    free(seen);
    return provinces;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]]; /* shorten the way for later */
        x = parent[x];
    }
    return x;
}

int find_circle_num(int n, int is_connected[n][n]) {
    int provinces = n;
    int *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (is_connected[i][j] != 1) continue;
            int a = find(parent, i), b = find(parent, j);
            if (a == b) continue;
            parent[a] = b;
            provinces--;
        }
    }
    free(parent);
    return provinces;
}
//// test
TEST(examples) {
    int one[][3] = {{1, 1, 0}, {1, 1, 0}, {0, 0, 1}}, two[][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    CHECK_INT(2, find_circle_num(3, one));
    CHECK_INT(3, find_circle_num(3, two));
}
