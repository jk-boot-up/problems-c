//// h
/* nums holds n numbers from 1 to n, each once or twice. Returns those that occur twice. */
Vec find_duplicates(const int *nums, int n);
//// v1
Vec find_duplicates(const int *nums, int n) {
    HashMap seen = {0};
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (!map_add(&seen, nums[i])) vec_push(&out, nums[i]);
    }
    map_free(&seen);
    return out;
}
//// v2
Vec find_duplicates(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    Vec out = {0};
    for (int k = 0; k < n; k++) {
        int i = abs(a[k]) - 1;
        if (a[i] < 0) vec_push(&out, i + 1);
        else a[i] = -a[i];
    }
    free(a);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC("[2,3]", find_duplicates(INTS(4, 3, 2, 7, 8, 2, 3, 1)));
    CHECK_VEC("[1]", find_duplicates(INTS(1, 1, 2)));
    CHECK_VEC("[]", find_duplicates(INTS(1)));
}
