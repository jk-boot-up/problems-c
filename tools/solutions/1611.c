//// h
/*
 * One operation flips bit 0, or bit i if bit i - 1 is 1 and all lower ones are 0. Returns the fewest operations to turn
 * n >= 0 into 0.
 */
int minimum_one_bit_operations(int n);
//// v1
int minimum_one_bit_operations(int n) {
    if (n == 0) return 0;
    int k = 31 - __builtin_clz((unsigned)n); /* the highest 1 bit */
    return (int)((2LL << k) - 1) - minimum_one_bit_operations(n ^ 1 << k);
}
//// v2
int minimum_one_bit_operations(int n) {
    int index = 0;
    for (; n > 0; n >>= 1) index ^= n;
    return index;
}
//// test
TEST(examples) {
    CHECK_INT(2, minimum_one_bit_operations(3));
    CHECK_INT(4, minimum_one_bit_operations(6));
    CHECK_INT(0, minimum_one_bit_operations(0));
    CHECK_INT(14, minimum_one_bit_operations(9));
    CHECK_INT(1023, minimum_one_bit_operations(512));
}
