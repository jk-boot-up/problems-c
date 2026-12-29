//// h
/* Every value occurs twice except one. Returns that one. */
int single_number(const int *nums, int n);
//// v1
int single_number(const int *nums, int n) {
    HashMap seen = {0}; /* the values seen an odd number of times */
    for (int i = 0; i < n; i++) {
        if (!map_add(&seen, nums[i])) map_remove(&seen, nums[i]);
    }
    int single = (int)map_next(&seen, NULL)->key;
    map_free(&seen);
    return single;
}
//// v2
int single_number(const int *nums, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) x ^= nums[i];
    return x;
}
//// test
TEST(examples) {
    CHECK_INT(1, single_number(INTS(2, 2, 1)));
    CHECK_INT(4, single_number(INTS(4, 1, 2, 1, 2)));
    CHECK_INT(1, single_number(INTS(1)));
}

TEST(negatives) {
    CHECK_INT(-5, single_number(INTS(-1, -5, -1)));
}
