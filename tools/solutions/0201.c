//// h
/* Returns the bitwise AND of all numbers from left to right (0 <= left <= right). */
int range_bitwise_and(int left, int right);
//// v1
int range_bitwise_and(int left, int right) {
    int out = left;
    for (long long x = left; x <= right && out != 0; x++) out &= (int)x;
    return out;
}
//// v2
int range_bitwise_and(int left, int right) {
    int shift = 0;
    while (left != right) {
        left >>= 1;
        right >>= 1;
        shift++;
    }
    return left << shift;
}
//// v3
int range_bitwise_and(int left, int right) {
    while (right > left) right &= right - 1; /* removes the lowest 1 */
    return right;
}
//// test
TEST(ands) {
    CHECK_INT(4, range_bitwise_and(5, 7));
    CHECK_INT(0, range_bitwise_and(0, 0));
    CHECK_INT(0, range_bitwise_and(1, 2147483647));
    CHECK_INT(12, range_bitwise_and(12, 15));
    CHECK_INT(6, range_bitwise_and(6, 6));
}
