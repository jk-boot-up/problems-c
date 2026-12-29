//// h
/* Returns the smallest positive integer that is not in nums. */
int first_missing_positive(const int *nums, int n);
//// v1
int first_missing_positive(const int *nums, int n) {
    HashMap present = {0};
    for (int i = 0; i < n; i++) map_add(&present, nums[i]);
    int candidate = 1;
    while (map_has(&present, candidate)) candidate++;
    map_free(&present);
    return candidate;
}
//// v2
int first_missing_positive(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    for (int i = 0; i < n; i++) { /* put every value v from 1 to n at index v - 1 */
        while (a[i] >= 1 && a[i] <= n && a[a[i] - 1] != a[i]) swap_int(&a[i], &a[a[i] - 1]);
    }
    int i = 0;
    while (i < n && a[i] == i + 1) i++;
    free(a);
    return i + 1;
}
//// test
TEST(examples) {
    CHECK_INT(3, first_missing_positive(INTS(1, 2, 0)));
    CHECK_INT(2, first_missing_positive(INTS(3, 4, -1, 1)));
    CHECK_INT(1, first_missing_positive(INTS(7, 8, 9, 11, 12)));
}

TEST(duplicates_and_full) {
    CHECK_INT(2, first_missing_positive(INTS(1, 1)));
    CHECK_INT(4, first_missing_positive(INTS(3, 1, 2)));
}
