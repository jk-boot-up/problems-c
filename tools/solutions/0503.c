//// h
/* The array is a circle. Writes to out[i] the first larger number behind nums[i], or -1. */
void next_greater_elements(const int *nums, int n, int *out);
//// v1
void next_greater_elements(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = -1;
        for (int step = 1; step < n; step++) {
            int next = nums[(i + step) % n];
            if (next > nums[i]) {
                out[i] = next;
                break;
            }
        }
    }
}
//// v2
void next_greater_elements(const int *nums, int n, int *out) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0; /* indices that still wait for a larger number */
    for (int i = 0; i < n; i++) out[i] = -1;
    for (int i = 0; i < 2 * n; i++) {
        int x = nums[i % n];
        while (size > 0 && nums[stack[size - 1]] < x) out[stack[--size]] = x;
        if (i < n) stack[size++] = i;
    }
    free(stack);
}
//// test
TEST(examples) {
    int out[5];
    next_greater_elements(INTS(1, 2, 1), out);
    CHECK_ARR(out, 3, 2, -1, 2);
    next_greater_elements(INTS(1, 2, 3, 4, 3), out);
    CHECK_ARR(out, 5, 2, 3, 4, -1, 4);
}
