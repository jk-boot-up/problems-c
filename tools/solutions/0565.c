//// h
/*
 * nums holds the numbers 0 to n - 1. Going from an index i to nums[i] again and again leads back to i. Returns the largest
 * number of indices on such a way.
 */
int array_nesting(const int *nums, int n);
//// v1
int array_nesting(const int *nums, int n) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int length = 1;
        for (int i = nums[start]; i != start; i = nums[i]) length++;
        best = imax(best, length);
    }
    return best;
}
//// v2
int array_nesting(const int *nums, int n) {
    int *a = copy_ints(nums, n), best = 0;
    for (int i = 0; i < n; i++) {
        int length = 0;
        for (int j = i; a[j] != -1; length++) {
            int next = a[j];
            a[j] = -1; /* visited */
            j = next;
        }
        best = imax(best, length);
    }
    free(a);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(4, array_nesting(INTS(5, 4, 0, 3, 1, 6, 2)));
    CHECK_INT(1, array_nesting(INTS(0, 1, 2)));
    CHECK_INT(3, array_nesting(INTS(1, 2, 0)));
    CHECK_INT(2, array_nesting(INTS(1, 0, 3, 2)));
}
