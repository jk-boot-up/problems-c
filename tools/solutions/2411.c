//// h
/*
 * Writes for each index i the length of the shortest contiguous part from i on whose OR is the largest possible one to out.
 * All numbers are from 0 to 10^9.
 */
void smallest_subarrays(const int *nums, int n, int *out);
//// v1
void smallest_subarrays(const int *nums, int n, int *out) {
    int *suffix = xcalloc((size_t)n + 1, sizeof *suffix); /* OR of all numbers from each index on */
    for (int i = n - 1; i >= 0; i--) suffix[i] = suffix[i + 1] | nums[i];
    for (int i = 0; i < n; i++) {
        int or = nums[i], end = i;
        while (or != suffix[i]) or |= nums[++end];
        out[i] = end - i + 1;
    }
    free(suffix);
}
//// v2
void smallest_subarrays(const int *nums, int n, int *out) {
    int next[30] = {0}; /* the closest index from i on with each bit */
    for (int i = n - 1; i >= 0; i--) {
        int end = i;
        for (int b = 0; b < 30; b++) {
            if ((nums[i] >> b & 1) == 1) next[b] = i;
            end = imax(end, next[b]);
        }
        out[i] = end - i + 1;
    }
}
//// test
TEST(examples) {
    int out[5];
    smallest_subarrays(INTS(1, 0, 2, 1, 3), out);
    CHECK_ARR(out, 5, 3, 3, 2, 2, 1);
    smallest_subarrays(INTS(1, 2), out);
    CHECK_ARR(out, 2, 2, 1);
    smallest_subarrays(INTS(0, 0), out);
    CHECK_ARR(out, 2, 1, 1);
}
