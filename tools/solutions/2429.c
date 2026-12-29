//// h
/* Returns the number x with as many 1 bits as num2 for which x ^ num1 is smallest. Both numbers are positive. */
int minimize_xor(int num1, int num2);
//// v1
int minimize_xor(int num1, int num2) {
    int left = __builtin_popcount(num2), x = 0;
    for (int bit = 30; bit >= 0 && left > 0; bit--) {
        if ((num1 >> bit & 1) == 0) continue;
        x |= 1 << bit;
        left--;
    }
    for (int bit = 0; left > 0; bit++) {
        if ((x >> bit & 1) == 1) continue;
        x |= 1 << bit;
        left--;
    }
    return x;
}
//// v2
int minimize_xor(int num1, int num2) {
    int x = num1, missing = __builtin_popcount(num2) - __builtin_popcount(num1);
    for (; missing > 0; missing--) x |= x + 1;
    for (; missing < 0; missing++) x &= x - 1;
    return x;
}
//// test
TEST(examples) {
    CHECK_INT(3, minimize_xor(3, 5));
    CHECK_INT(3, minimize_xor(1, 12));
    CHECK_INT(24, minimize_xor(25, 72));
    CHECK_INT(1000000000, minimize_xor(1000000000, 1000000000));
    CHECK_INT(8, minimize_xor(13, 1));
}
