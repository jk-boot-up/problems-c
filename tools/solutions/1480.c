//// h
/* Writes the sum of nums[0] to nums[i] to out[i]. */
void running_sum(const int *nums, int n, int *out);
//// v1
void running_sum(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = 0; j <= i; j++) out[i] += nums[j];
    }
}
//// v2
void running_sum(const int *nums, int n, int *out) {
    int sum = 0;
    for (int i = 0; i < n; i++) out[i] = sum += nums[i];
}
//// test
TEST(examples) {
    int out[5];
    running_sum(INTS(1, 2, 3, 4), out);
    CHECK_ARR(out, 4, 1, 3, 6, 10);
    running_sum(INTS(3, 1, 2, 10, 1), out);
    CHECK_ARR(out, 5, 3, 4, 6, 16, 17);
}
