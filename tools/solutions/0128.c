//// h
/* Returns the length of the longest run of consecutive values, in any order in nums. */
int longest_consecutive(const int *nums, int n);
//// v1
int longest_consecutive(const int *nums, int n) {
    if (n == 0) return 0;
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int best = 1, run = 1;
    for (int i = 1; i < n; i++) {
        if (a[i] == a[i - 1]) continue;
        run = a[i] - 1 == a[i - 1] ? run + 1 : 1;
        best = imax(best, run);
    }
    free(a);
    return best;
}
//// v2
int longest_consecutive(const int *nums, int n) {
    HashMap set = {0};
    for (int i = 0; i < n; i++) map_add(&set, nums[i]);
    int best = 0;
    for (MapEntry *e = map_next(&set, NULL); e; e = map_next(&set, e)) {
        if (!map_has(&set, e->key - 1)) { /* the start of a run */
            int len = 1;
            while (map_has(&set, e->key + len)) len++;
            best = imax(best, len);
        }
    }
    map_free(&set);
    return best;
}
//// test
TEST(example1) {
    CHECK_INT(4, longest_consecutive(INTS(100, 4, 200, 1, 3, 2)));
}

TEST(with_duplicates) {
    CHECK_INT(9, longest_consecutive(INTS(0, 3, 7, 2, 5, 8, 4, 6, 0, 1)));
}

TEST(empty) {
    CHECK_INT(0, longest_consecutive(NULL, 0));
}
