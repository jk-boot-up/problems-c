//// h
/* Returns an array whose element i is the product of all the other values. The caller frees it. */
int *product_except_self(const int *nums, int n);
//// v1
int *product_except_self(const int *nums, int n) {
    size_t size = (size_t)n * sizeof(int);
    int *left = xmalloc(size), *right = xmalloc(size), *answer = xmalloc(size);
    left[0] = 1;
    for (int i = 1; i < n; i++) left[i] = left[i - 1] * nums[i - 1];
    right[n - 1] = 1;
    for (int i = n - 2; i >= 0; i--) right[i] = right[i + 1] * nums[i + 1];
    for (int i = 0; i < n; i++) answer[i] = left[i] * right[i];
    free(left);
    free(right);
    return answer;
}
//// v2
int *product_except_self(const int *nums, int n) {
    int *answer = xmalloc((size_t)n * sizeof *answer);
    answer[0] = 1;
    for (int i = 1; i < n; i++) {
        answer[i] = answer[i - 1] * nums[i - 1];
    }
    int suffix = 1;
    for (int i = n - 1; i >= 0; i--) {
        answer[i] *= suffix;
        suffix *= nums[i];
    }
    return answer;
}
//// test
TEST(example1) {
    int *answer = product_except_self(INTS(1, 2, 3, 4));
    CHECK_ARR(answer, 4, 24, 12, 8, 6);
    free(answer);
}

TEST(with_zero) {
    int *answer = product_except_self(INTS(-1, 1, 0, -3, 3));
    CHECK_ARR(answer, 5, 0, 0, 9, 0, 0);
    free(answer);
}

TEST(two_elements) {
    int *answer = product_except_self(INTS(2, 3));
    CHECK_ARR(answer, 2, 3, 2);
    free(answer);
}
