//// h
/* Every value occurs three times except one, which occurs once. Returns that one. */
int single_number(const int *nums, int n);
//// v1
int single_number(const int *nums, int n) {
    uint32_t result = 0;
    for (int bit = 0; bit < 32; bit++) {
        int count = 0;
        for (int i = 0; i < n; i++) count += ((uint32_t)nums[i] >> bit) & 1;
        if (count % 3 != 0) result |= (uint32_t)1 << bit;
    }
    return (int)result;
}
//// v2
int single_number(const int *nums, int n) {
    int ones = 0, twos = 0; /* bits seen once / twice, modulo three */
    for (int i = 0; i < n; i++) {
        ones = (ones ^ nums[i]) & ~twos;
        twos = (twos ^ nums[i]) & ~ones;
    }
    return ones;
}
//// test
TEST(examples) {
    CHECK_INT(3, single_number(INTS(2, 2, 3, 2)));
    CHECK_INT(99, single_number(INTS(0, 1, 0, 1, 0, 1, 99)));
}

TEST(negative) {
    CHECK_INT(-4, single_number(INTS(-2, -2, 1, 1, -4, 1, -2)));
}
