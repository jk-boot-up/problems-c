//// h
/* Each pair names two of the people 1 to n who dislike each other. Returns whether two groups without such pairs exist. */
bool possible_bipartition(int n, int (*dislikes)[2], int count);
//// v1
bool possible_bipartition(int n, int (*dislikes)[2], int count) {
    size_t size = (size_t)n + 1;
    Vec *graph = xcalloc(size, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[dislikes[i][0]], dislikes[i][1]);
        vec_push(&graph[dislikes[i][1]], dislikes[i][0]);
    }
    int *color = xcalloc(size, sizeof *color), *queue = xmalloc(size * sizeof *queue), head = 0, tail = 0; /* 0, 1 or -1 */
    bool possible = true;
    for (int i = 1; i <= n && possible; i++) {
        if (color[i] != 0) continue;
        color[i] = 1;
        queue[tail++] = i;
        while (head < tail && possible) {
            int x = queue[head++];
            for (int k = 0; k < graph[x].len; k++) {
                int y = graph[x].data[k];
                if (color[y] == color[x]) possible = false;
                if (color[y] != 0) continue;
                color[y] = -color[x];
                queue[tail++] = y;
            }
        }
    }
    for (int i = 0; i <= n; i++) vec_free(&graph[i]);
    free(graph);
    free(color);
    free(queue);
    return possible;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

/* Puts b in one group with all other enemies of a. */
static void add_enemy(int *parent, int *enemy, int a, int b) {
    if (enemy[a] == 0) enemy[a] = b;
    else parent[find(parent, b)] = find(parent, enemy[a]);
}

bool possible_bipartition(int n, int (*dislikes)[2], int count) {
    int *parent = xmalloc(((size_t)n + 1) * sizeof *parent), *enemy = xcalloc((size_t)n + 1, sizeof *enemy);
    bool possible = true;
    for (int i = 0; i <= n; i++) parent[i] = i;
    for (int i = 0; i < count && possible; i++) {
        int a = dislikes[i][0], b = dislikes[i][1];
        possible = find(parent, a) != find(parent, b);
        add_enemy(parent, enemy, a, b);
        add_enemy(parent, enemy, b, a);
    }
    free(parent);
    free(enemy);
    return possible;
}
//// test
TEST(examples) {
    CHECK(possible_bipartition(4, ROWS(2, {1, 2}, {1, 3}, {2, 4})));
    CHECK(!possible_bipartition(3, ROWS(2, {1, 2}, {1, 3}, {2, 3})));
    CHECK(!possible_bipartition(5, ROWS(2, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {1, 5})));
    CHECK(possible_bipartition(1, NULL, 0));
    CHECK(possible_bipartition(6, ROWS(2, {1, 2}, {3, 4}, {5, 6}, {1, 4}, {3, 6})));
}
