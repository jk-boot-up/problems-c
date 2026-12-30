//// h
/* Returns whether all different values occur a different number of times. */
bool unique_occurrences(const int *arr, int n);
//// v1
bool unique_occurrences(const int *arr, int n) {
    int *a = copy_ints(arr, n), *counts = xcalloc((size_t)n, sizeof *counts);
    sort_ints(a, n);
    int groups = 0;
    for (int i = 0; i < n; i++) {
        if (i == 0 || a[i] != a[i - 1]) groups++;
        counts[groups - 1]++;
    }
    sort_ints(counts, groups);
    bool unique = true;
    for (int i = 1; i < groups && unique; i++) unique = counts[i] != counts[i - 1];
    free(a);
    free(counts);
    return unique;
}
//// v2
bool unique_occurrences(const int *arr, int n) {
    HashMap count = {0}, seen = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, arr[i]);
    bool unique = true;
    for (MapEntry *e = map_next(&count, NULL); e && unique; e = map_next(&count, e)) {
        unique = map_add(&seen, e->value);
    }
    map_free(&count);
    map_free(&seen);
    return unique;
}
//// test
TEST(examples) {
    CHECK(unique_occurrences(INTS(1, 2, 2, 1, 1, 3)));
    CHECK(!unique_occurrences(INTS(1, 2)));
    CHECK(unique_occurrences(INTS(-3, 0, 1, -3, 1, 1, 1, -3, 10, 0)));
}
