//// h
/* nums holds the numbers 0 to n - 1 in some order. Replaces all nums[i] by the old nums[nums[i]] at the same time. */
void build_array(int *nums, int n);
//// v1
void build_array(int *nums, int n) {
    int *built = xmalloc((size_t)n * sizeof *built);
    for (int i = 0; i < n; i++) built[i] = nums[nums[i]];
    memcpy(nums, built, (size_t)n * sizeof *nums);
    free(built);
}
//// v2
void build_array(int *nums, int n) {
    for (int i = 0; i < n; i++) nums[i] += n * (nums[nums[i]] % n);
    for (int i = 0; i < n; i++) nums[i] /= n;
}
//// sub
The input stays unchanged, so nothing can be overwritten too early. => The input stays unchanged until the second array is complete, so nothing can be overwritten too early.
**O(n)** — the result array. => **O(n)** — the second array.
//// test
TEST(examples) {
    int a[] = {0, 2, 1, 5, 3, 4}, b[] = {5, 0, 1, 2, 3, 4}, c[] = {0};
    build_array(a, 6);
    CHECK_ARR(a, 6, 0, 1, 2, 4, 5, 3);
    build_array(b, 6);
    CHECK_ARR(b, 6, 4, 5, 0, 1, 2, 3);
    build_array(c, 1);
    CHECK_ARR(c, 1, 0);
}
