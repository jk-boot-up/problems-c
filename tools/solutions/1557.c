//// h
/*
 * The m edges {from, to} have no cycle. Returns the smallest set of vertices from which all n vertices can be reached,
 * sorted. The caller frees it.
 */
Vec find_smallest_set_of_vertices(int n, int (*edges)[2], int m);
//// v1
Vec find_smallest_set_of_vertices(int n, int (*edges)[2], int m) {
    Vec out = {0};
    for (int v = 0; v < n; v++) {
        int i = 0;
        while (i < m && edges[i][1] != v) i++;
        if (i == m) vec_push(&out, v);
    }
    return out;
}
//// v2
Vec find_smallest_set_of_vertices(int n, int (*edges)[2], int m) {
    bool *reached = xcalloc((size_t)n, sizeof *reached);
    for (int i = 0; i < m; i++) reached[edges[i][1]] = true;
    Vec out = {0};
    for (int v = 0; v < n; v++) {
        if (!reached[v]) vec_push(&out, v);
    }
    free(reached);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC("[0,3]", find_smallest_set_of_vertices(6, ROWS(2, {0, 1}, {0, 2}, {2, 5}, {3, 4}, {4, 2})));
    CHECK_VEC("[0,2,3]", find_smallest_set_of_vertices(5, ROWS(2, {0, 1}, {2, 1}, {3, 1}, {1, 4}, {2, 4})));
}
