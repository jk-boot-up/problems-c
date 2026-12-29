//// h
/* Writes the n numbers twice, one copy behind the other, to out (2 * n numbers). */
void get_concatenation(const int *nums, int n, int *out);
//// v1
void get_concatenation(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) out[i] = out[i + n] = nums[i];
}
//// v2
void get_concatenation(const int *nums, int n, int *out) {
    size_t size = (size_t)n * sizeof *nums;
    memcpy(out, nums, size);
    memcpy(out + n, nums, size);
}
//// sub
`Arrays.copyOf` creates the longer array with the first copy, `memmove` writes the second one behind it. Both copy blocks of memory, which is faster than a loop over the elements. => One `memcpy` writes the first copy, another one the second copy behind it. It moves whole blocks of memory, which is at least as fast as a loop over the elements.
//// test
TEST(examples) {
    int out[8];
    get_concatenation(INTS(1, 2, 1), out);
    CHECK_ARR(out, 6, 1, 2, 1, 1, 2, 1);
    get_concatenation(INTS(1, 3, 2, 1), out);
    CHECK_ARR(out, 8, 1, 3, 2, 1, 1, 3, 2, 1);
    get_concatenation(INTS(9), out);
    CHECK_ARR(out, 2, 9, 9);
}
