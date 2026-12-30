//// h
/*
 * The n - 1 one-way roads {from, to} form a tree over the cities 0 to n - 1. Returns how many must be turned so that every
 * city can reach city 0.
 */
int min_reorder(int n, int (*connections)[2], int count);
//// v1
int min_reorder(int n, int (*connections)[2], int count) {
    bool *reached = xcalloc((size_t)n, sizeof *reached);
    reached[0] = true;
    int cities = 1, turned = 0;
    while (cities < n) {
        for (int i = 0; i < count; i++) {
            bool *from = &reached[connections[i][0]], *to = &reached[connections[i][1]];
            if (*from == *to) continue;
            if (*from) turned++; /* the road leads away from city 0 */
            *from = *to = true;
            cities++;
        }
    }
    free(reached);
    return turned;
}
//// v2
int min_reorder(int n, int (*connections)[2], int count) {
    Vec *roads = xcalloc((size_t)n, sizeof *roads); /* the roads at each city, by index */
    for (int i = 0; i < count; i++) {
        vec_push(&roads[connections[i][0]], i);
        vec_push(&roads[connections[i][1]], i);
    }
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0, flips = 0;
    seen[0] = true;
    stack[size++] = 0;
    while (size > 0) {
        int u = stack[--size];
        for (int i = 0; i < roads[u].len; i++) {
            const int *road = connections[roads[u].data[i]];
            bool away = road[0] == u;
            int next = away ? road[1] : road[0];
            if (seen[next]) continue;
            seen[next] = true;
            flips += away;
            stack[size++] = next;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&roads[i]);
    free(roads);
    free(seen);
    free(stack);
    return flips;
}
//// test
TEST(examples) {
    CHECK_INT(3, min_reorder(6, ROWS(2, {0, 1}, {1, 3}, {2, 3}, {4, 0}, {4, 5})));
    CHECK_INT(2, min_reorder(5, ROWS(2, {1, 0}, {1, 2}, {3, 2}, {3, 4})));
    CHECK_INT(0, min_reorder(3, ROWS(2, {1, 0}, {2, 0})));
}
