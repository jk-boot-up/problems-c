//// h
/* Two numbers occur once, all others twice. Writes the two to out, in any order. */
void single_number(const int *nums, int n, int out[2]);
//// v1
void single_number(const int *nums, int n, int out[2]) {
    HashMap open = {0};
    for (int i = 0; i < n; i++) {
        if (!map_add(&open, nums[i])) map_remove(&open, nums[i]);
    }
    int size = 0;
    for (MapEntry *e = map_next(&open, NULL); e; e = map_next(&open, e)) out[size++] = (int)e->key;
    map_free(&open);
}
//// v2
void single_number(const int *nums, int n, int out[2]) {
    int x = 0;
    for (int i = 0; i < n; i++) x ^= nums[i];
    unsigned bit = (unsigned)x & (0u - (unsigned)x); /* the lowest 1 of x: here, the two numbers differ */
    out[0] = out[1] = 0;
    for (int i = 0; i < n; i++) out[((unsigned)nums[i] & bit) == 0] ^= nums[i];
}
//// test
/* Checks the result in ascending order. */
static void check(const int *nums, int n, int small, int large) {
    int out[2];
    single_number(nums, n, out);
    sort_ints(out, 2);
    CHECK_ARR(out, 2, small, large);
}

TEST(examples) {
    check(INTS(1, 2, 1, 3, 2, 5), 3, 5);
    check(INTS(-1, 0), -1, 0);
    check(INTS(0, 1), 0, 1);
    check(INTS(7, 4, INT_MIN, 4), INT_MIN, 7);
}
