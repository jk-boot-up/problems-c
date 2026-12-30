//// h
/* nums should hold 1 to n, but one number occurs twice and another is missing. Writes {twice, missing} to out. */
void find_error_nums(const int *nums, int n, int out[2]);
//// v1
void find_error_nums(const int *nums, int n, int out[2]) {
    for (int x = 1; x <= n; x++) {
        int count = 0;
        for (int i = 0; i < n; i++) count += nums[i] == x;
        if (count == 2) out[0] = x;
        if (count == 0) out[1] = x;
    }
}
//// v2
void find_error_nums(const int *nums, int n, int out[2]) {
    int *count = xcalloc((size_t)n + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int x = 1; x <= n; x++) {
        if (count[x] == 2) out[0] = x;
        if (count[x] == 0) out[1] = x;
    }
    free(count);
}
//// v3
void find_error_nums(const int *nums, int n, int out[2]) {
    long long difference = 0, squares = 0;
    for (int i = 0; i < n; i++) {
        long long expected = i + 1, x = nums[i];
        difference += x - expected;
        squares += x * x - expected * expected;
    }
    long long sum = squares / difference;
    out[0] = (int)((sum + difference) / 2);
    out[1] = (int)(sum - out[0]);
}
//// test
TEST(examples) {
    int out[2];
    find_error_nums(INTS(1, 2, 2, 4), out);
    CHECK_ARR(out, 2, 2, 3);
    find_error_nums(INTS(1, 1), out);
    CHECK_ARR(out, 2, 1, 2);
    find_error_nums(INTS(3, 2, 3), out);
    CHECK_ARR(out, 2, 3, 1);
}
