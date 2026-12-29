//// h
/* Writes for each prime number the smallest a with (a | a + 1) == nums[i] to out, or -1 if there is none. */
void min_bitwise_array(const int *nums, int n, int *out);
//// v1
void min_bitwise_array(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        out[i] = -1;
        for (int bit = 1 << 29; bit > 0 && out[i] < 0; bit >>= 1) {
            int a = x - bit;
            if ((x & bit) != 0 && (a | (a + 1)) == x) out[i] = a;
        }
    }
}
//// v2
void min_bitwise_array(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int x = nums[i], above = (x + 1) & -(x + 1); /* the lowest zero of x */
        out[i] = x == 2 ? -1 : x - above / 2;
    }
}
//// test
TEST(examples) {
    int out[4];
    min_bitwise_array(INTS(2, 3, 5, 7), out);
    CHECK_ARR(out, 4, -1, 1, 4, 3);
    min_bitwise_array(INTS(11, 13, 31), out);
    CHECK_ARR(out, 3, 9, 12, 15);
    min_bitwise_array(INTS(999999937), out);
    CHECK_ARR(out, 1, 999999936);
}
