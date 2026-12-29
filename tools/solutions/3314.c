//// h
/* Writes for each of the n primes the smallest x with (x | (x + 1)) == prime to out, or -1. */
void min_bitwise_array(const int *nums, int n, int *out);
//// v1
void min_bitwise_array(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int x = 1;
        while (x < nums[i] && (x | (x + 1)) != nums[i]) x++;
        out[i] = x < nums[i] ? x : -1;
    }
}
//// v2
void min_bitwise_array(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int p = nums[i], low = ~p & (p + 1); /* the lowest 0 bit */
        out[i] = p == 2 ? -1 : p - low / 2;
    }
}
//// test
TEST(examples) {
    int out[4];
    min_bitwise_array(INTS(2, 3, 5, 7), out);
    CHECK_ARR(out, 4, -1, 1, 4, 3);
    min_bitwise_array(INTS(11, 13, 31), out);
    CHECK_ARR(out, 3, 9, 12, 15);
    min_bitwise_array(INTS(991), out);
    CHECK_ARR(out, 1, 975);
}
