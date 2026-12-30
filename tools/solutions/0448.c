//// h
/* nums holds n numbers from 1 to n. Returns the numbers of this range that are missing, in ascending order. */
Vec find_disappeared_numbers(const int *nums, int n);
//// v1
Vec find_disappeared_numbers(const int *nums, int n) {
    bool *seen = xcalloc((size_t)n + 1, sizeof *seen);
    for (int i = 0; i < n; i++) seen[nums[i]] = true;
    Vec out = {0};
    for (int x = 1; x <= n; x++) {
        if (!seen[x]) vec_push(&out, x);
    }
    free(seen);
    return out;
}
//// v2
Vec find_disappeared_numbers(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    for (int k = 0; k < n; k++) {
        int i = abs(a[k]) - 1;
        if (a[i] > 0) a[i] = -a[i];
    }
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (a[i] > 0) vec_push(&out, i + 1);
    }
    free(a);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC("[5,6]", find_disappeared_numbers(INTS(4, 3, 2, 7, 8, 2, 3, 1)));
    CHECK_VEC("[2]", find_disappeared_numbers(INTS(1, 1)));
}
