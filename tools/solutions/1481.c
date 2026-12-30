//// h
/* Removes exactly k of the n numbers. Returns the smallest possible number of different values that are left. */
int find_least_num_of_unique_ints(const int *arr, int n, int k);
//// v1
int find_least_num_of_unique_ints(const int *arr, int n, int k) {
    HashMap count = {0};
    Vec counts = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, arr[i]);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) vec_push(&counts, (int)e->value);
    sort_ints(counts.data, counts.len);
    int gone = 0;
    while (gone < counts.len && counts.data[gone] <= k) k -= counts.data[gone++];
    int left = counts.len - gone;
    map_free(&count);
    vec_free(&counts);
    return left;
}
//// v2
int find_least_num_of_unique_ints(const int *arr, int n, int k) {
    HashMap count = {0};
    int *values = xcalloc((size_t)n + 1, sizeof *values); /* values[f]: how many values occur f times */
    for (int i = 0; i < n; i++) ++*map_at(&count, arr[i]);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) values[e->value]++;
    int left = count.size;
    for (int f = 1; f <= k; f++) {
        int gone = imin(k / f, values[f]);
        left -= gone;
        k -= gone * f;
    }
    map_free(&count);
    free(values);
    return left;
}
//// test
TEST(examples) {
    CHECK_INT(1, find_least_num_of_unique_ints(INTS(5, 5, 4), 1));
    CHECK_INT(2, find_least_num_of_unique_ints(INTS(4, 3, 1, 1, 3, 3, 2), 3));
    CHECK_INT(0, find_least_num_of_unique_ints(INTS(1, 1), 2));
    CHECK_INT(3, find_least_num_of_unique_ints(INTS(1, 2, 3), 0));
}
