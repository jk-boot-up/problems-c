//// h
/* The numbers are from 0 to 100. Writes to out[i] how many of them are smaller than nums[i]. */
void smaller_numbers_than_current(const int *nums, int n, int *out);
//// v1
void smaller_numbers_than_current(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = 0; j < n; j++) out[i] += nums[j] < nums[i];
    }
}
//// v2
void smaller_numbers_than_current(const int *nums, int n, int *out) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    HashMap first = {0}; /* the first place of each number; going backwards, it is stored last */
    for (int i = n - 1; i >= 0; i--) map_put(&first, sorted[i], i);
    for (int i = 0; i < n; i++) out[i] = (int)map_get(&first, nums[i], 0);
    map_free(&first);
    free(sorted);
}
//// v3
void smaller_numbers_than_current(const int *nums, int n, int *out) {
    int less[102] = {0}; /* less[x] = numbers below x */
    for (int i = 0; i < n; i++) less[nums[i] + 1]++;
    for (int x = 1; x < 102; x++) less[x] += less[x - 1];
    for (int i = 0; i < n; i++) out[i] = less[nums[i]];
}
//// test
TEST(examples) {
    int out[5];
    smaller_numbers_than_current(INTS(8, 1, 2, 2, 3), out);
    CHECK_ARR(out, 5, 4, 0, 1, 1, 3);
    smaller_numbers_than_current(INTS(6, 5, 4, 8), out);
    CHECK_ARR(out, 4, 2, 1, 0, 3);
    smaller_numbers_than_current(INTS(7, 7, 7, 7), out);
    CHECK_ARR(out, 4, 0, 0, 0, 0);
}
