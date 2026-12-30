//// h
/*
 * nums is a circle of n numbers. Writes for each of the q queried indices the distance to the closest other index with the
 * same number to out, or -1.
 */
void solve_queries(const int *nums, int n, const int *queries, int q, int *out);
//// v1
void solve_queries(const int *nums, int n, const int *queries, int q, int *out) {
    for (int k = 0; k < q; k++) {
        int i = queries[k], d = 1;
        while (2 * d <= n && nums[(i + d) % n] != nums[i] && nums[(i - d + n) % n] != nums[i]) d++;
        out[k] = 2 * d <= n ? d : -1;
    }
}
//// v2
void solve_queries(const int *nums, int n, const int *queries, int q, int *out) {
    int *distance = xmalloc((size_t)n * sizeof *distance);
    for (int i = 0; i < n; i++) distance[i] = n;
    HashMap last = {0}; /* number -> its last position */
    for (int i = 0; i < 2 * n; i++) {
        const long long *found = map_find(&last, nums[i % n]);
        if (found) {
            int before = (int)*found;
            distance[i % n] = imin(distance[i % n], i - before);
            distance[before % n] = imin(distance[before % n], i - before);
        }
        map_put(&last, nums[i % n], i);
    }
    for (int k = 0; k < q; k++) out[k] = distance[queries[k]] == n ? -1 : distance[queries[k]];
    free(distance);
    map_free(&last);
}
//// test
TEST(examples) {
    int out[4];
    solve_queries(INTS(1, 3, 1, 4, 1, 3, 2), INTS(0, 3, 5), out);
    CHECK_ARR(out, 3, 2, -1, 3);
    solve_queries(INTS(1, 2, 3, 4), INTS(0, 1, 2, 3), out);
    CHECK_ARR(out, 4, -1, -1, -1, -1);
    solve_queries(INTS(6, 6), INTS(0, 1), out);
    CHECK_ARR(out, 2, 1, 1);
    solve_queries(INTS(5, 2, 3, 5), INTS(3), out);
    CHECK_ARR(out, 1, 1);
}
