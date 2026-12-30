//// h
/* The edges (at least two) join one center with all other nodes 1 to count + 1. Returns the center. */
int find_center(int (*edges)[2], int count);
//// v1
int find_center(int (*edges)[2], int count) {
    int *degree = xcalloc((size_t)count + 2, sizeof *degree), center = 1;
    for (int i = 0; i < count; i++) {
        degree[edges[i][0]]++;
        degree[edges[i][1]]++;
    }
    while (degree[center] < count) center++;
    free(degree);
    return center;
}
//// v2
int find_center(int (*edges)[2], int count) {
    (void)count; /* two edges are enough */
    int a = edges[0][0], b = edges[0][1];
    return a == edges[1][0] || a == edges[1][1] ? a : b;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_center(ROWS(2, {1, 2}, {2, 3}, {4, 2})));
    CHECK_INT(1, find_center(ROWS(2, {1, 2}, {5, 1}, {1, 3}, {1, 4})));
    CHECK_INT(3, find_center(ROWS(2, {1, 3}, {3, 2})));
}
