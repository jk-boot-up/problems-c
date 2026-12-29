//// h
/* Returns the sum of the XOR of all 2^n subsets of the array. */
int subset_xor_sum(const int *nums, int n);
//// v1
static int sum(const int *nums, int n, int chosen) {
    return n == 0 ? chosen : sum(nums + 1, n - 1, chosen) + sum(nums + 1, n - 1, chosen ^ nums[0]);
}

int subset_xor_sum(const int *nums, int n) { return sum(nums, n, 0); }
//// v2
int subset_xor_sum(const int *nums, int n) {
    int bits = 0;
    for (int i = 0; i < n; i++) bits |= nums[i];
    return bits << (n - 1);
}
//// test
TEST(examples) {
    CHECK_INT(6, subset_xor_sum(INTS(1, 3)));
    CHECK_INT(28, subset_xor_sum(INTS(5, 1, 6)));
    CHECK_INT(480, subset_xor_sum(INTS(3, 4, 5, 6, 7, 8)));
    CHECK_INT(7, subset_xor_sum(INTS(7)));
}
