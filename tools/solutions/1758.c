//// h
/* s consists of 0 and 1. Returns the fewest digits to change so that no two neighbours are equal. */
int min_operations(const char *s);
//// v1
int min_operations(const char *s) {
    int zero = 0, one = 0; /* fewest changes if the last digit is 0 or 1 */
    for (; *s; s++) {
        int next_zero = one + (*s != '0'), next_one = zero + (*s != '1');
        zero = next_zero;
        one = next_one;
    }
    return imin(zero, one);
}
//// v2
int min_operations(const char *s) {
    int wrong = 0, n = 0; /* wrong: differences to 0101... */
    for (; s[n]; n++) wrong += s[n] - '0' != n % 2;
    return imin(wrong, n - wrong);
}
//// test
TEST(examples) {
    CHECK_INT(1, min_operations("0100"));
    CHECK_INT(0, min_operations("10"));
    CHECK_INT(2, min_operations("1111"));
}
