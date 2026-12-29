//// h
/* Writes the rank of each number to out: 1 for the smallest value, 2 for the next larger one, and so on. */
void array_rank_transform(const int *arr, int n, int *out);
//// v1
void array_rank_transform(const int *arr, int n, int *out) {
    for (int i = 0; i < n; i++) {
        HashMap smaller = {0};
        for (int j = 0; j < n; j++) {
            if (arr[j] < arr[i]) map_add(&smaller, arr[j]);
        }
        out[i] = smaller.size + 1;
        map_free(&smaller);
    }
}
//// v2
void array_rank_transform(const int *arr, int n, int *out) {
    int *sorted = copy_ints(arr, n);
    HashMap rank = {0};
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) {
        if (!map_has(&rank, sorted[i])) map_put(&rank, sorted[i], rank.size + 1);
    }
    for (int i = 0; i < n; i++) out[i] = (int)map_get(&rank, arr[i], 0);
    free(sorted);
    map_free(&rank);
}
//// sub
`map.size() + 1` => `rank.size + 1`
//// test
TEST(examples) {
    int out[9];
    array_rank_transform(INTS(40, 10, 20, 30), out);
    CHECK_ARR(out, 4, 4, 1, 2, 3);
    array_rank_transform(INTS(100, 100, 100), out);
    CHECK_ARR(out, 3, 1, 1, 1);
    array_rank_transform(INTS(37, 12, 28, 9, 100, 56, 80, 5, 12), out);
    CHECK_ARR(out, 9, 5, 3, 4, 2, 8, 6, 7, 1, 3);
    array_rank_transform(NULL, 0, out);
}
