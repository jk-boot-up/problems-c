//// h
/*
 * A and B hold the numbers from 1 to n (n <= 50) in some order. Writes to out[i] how many numbers occur in both among the
 * first i + 1 ones.
 */
void find_the_prefix_common_array(const int *A, const int *B, int n, int *out);
//// v1
void find_the_prefix_common_array(const int *A, const int *B, int n, int *out) {
    unsigned long long a = 0, b = 0;
    for (int i = 0; i < n; i++) {
        a |= 1ULL << A[i];
        b |= 1ULL << B[i];
        out[i] = __builtin_popcountll(a & b);
    }
}
//// v2
void find_the_prefix_common_array(const int *A, const int *B, int n, int *out) {
    bool *seen = xcalloc((size_t)n + 1, sizeof *seen);
    int common = 0;
    for (int i = 0; i < n; i++) {
        int both[] = {A[i], B[i]};
        for (int k = 0; k < 2; k++) {
            common += seen[both[k]];
            seen[both[k]] = true;
        }
        out[i] = common;
    }
    free(seen);
}
//// sub
Every prefix is a `long long` with one bit per value. => Every prefix is an `unsigned long long` with one bit per value.
`bitCount` counts them. => `__builtin_popcountll` counts them.
//// test
TEST(examples) {
    int out[4];
    find_the_prefix_common_array((int[]){1, 3, 2, 4}, (int[]){3, 1, 2, 4}, 4, out);
    CHECK_ARR(out, 4, 0, 2, 3, 4);
    find_the_prefix_common_array((int[]){2, 3, 1}, (int[]){3, 1, 2}, 3, out);
    CHECK_ARR(out, 3, 0, 1, 3);
    find_the_prefix_common_array((int[]){1}, (int[]){1}, 1, out);
    CHECK_ARR(out, 1, 1);
}
