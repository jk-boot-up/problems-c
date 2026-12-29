//// h
/* Returns the third largest different number, or the largest one if there are fewer than three. */
int third_max(const int *nums, int n);
//// v1
int third_max(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), different = 1;
    sort_ints(sorted, n);
    int result = sorted[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        if (sorted[i] == sorted[i + 1] || ++different < 3) continue;
        result = sorted[i];
        break;
    }
    free(sorted);
    return result;
}
//// v2
int third_max(const int *nums, int n) {
    const int *first = NULL, *second = NULL, *third = NULL; /* NULL: not found yet */
    for (const int *x = nums; x < nums + n; x++) {
        if ((first && *x == *first) || (second && *x == *second)) continue;
        if (!first || *x > *first) {
            third = second;
            second = first;
            first = x;
        } else if (!second || *x > *second) {
            third = second;
            second = x;
        } else if (!third || *x > *third) {
            third = x;
        }
    }
    return third ? *third : *first;
}
//// sub
`NULL` marks an empty place => The places are pointers into the array, and `NULL` marks an empty place
//// test
TEST(examples) {
    CHECK_INT(1, third_max(INTS(3, 2, 1)));
    CHECK_INT(2, third_max(INTS(1, 2)));
    CHECK_INT(1, third_max(INTS(2, 2, 3, 1)));
    CHECK_INT(INT_MIN, third_max(INTS(1, 2, INT_MIN)));
}
