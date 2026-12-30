//// h
/*
 * nums is sorted; an edge links two of the n nodes if their numbers differ by at most max_diff. Writes for each of the q
 * queries {u, v} to out whether there is a path from u to v.
 */
void path_existence_queries(int n, const int *nums, int max_diff, int (*queries)[2], int q, bool *out);
//// v1
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

void path_existence_queries(int n, const int *nums, int max_diff, int (*queries)[2], int q, bool *out) {
    int *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 1; i < n; i++) {
        if (nums[i] - nums[i - 1] <= max_diff) parent[find(parent, i)] = find(parent, i - 1);
    }
    for (int i = 0; i < q; i++) out[i] = find(parent, queries[i][0]) == find(parent, queries[i][1]);
    free(parent);
}
//// v2
void path_existence_queries(int n, const int *nums, int max_diff, int (*queries)[2], int q, bool *out) {
    int *group = xcalloc((size_t)n, sizeof *group);
    for (int i = 1; i < n; i++) group[i] = group[i - 1] + (nums[i] - nums[i - 1] > max_diff);
    for (int i = 0; i < q; i++) out[i] = group[queries[i][0]] == group[queries[i][1]];
    free(group);
}
//// test
TEST(examples) {
    bool out[4];
    path_existence_queries(2, (int[]){1, 3}, 1, ROWS(2, {0, 0}, {0, 1}), out);
    CHECK(out[0] && !out[1]);
    path_existence_queries(4, (int[]){2, 5, 6, 8}, 2, ROWS(2, {0, 1}, {0, 2}, {1, 3}, {2, 3}), out);
    CHECK(!out[0] && !out[1] && out[2] && out[3]);
    path_existence_queries(3, (int[]){4, 4, 4}, 0, ROWS(2, {2, 0}), out);
    CHECK(out[0]);
}
