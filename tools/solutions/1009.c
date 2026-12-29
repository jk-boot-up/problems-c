//// h
/* Returns the number whose binary form has a 0 for each 1 of n and a 1 for each 0 (n < 10^9). */
int bitwise_complement(int n);
//// v1
int bitwise_complement(int n) {
    int out = 0, place = 1;
    do {
        if (n % 2 == 0) out += place;
        n /= 2;
        place *= 2;
    } while (n > 0);
    return out;
}
//// v2
int bitwise_complement(int n) {
    int mask = 1;
    while (mask < n) mask = mask << 1 | 1;
    return n ^ mask;
}
//// test
TEST(complements) {
    CHECK_INT(2, bitwise_complement(5));
    CHECK_INT(0, bitwise_complement(7));
    CHECK_INT(5, bitwise_complement(10));
    CHECK_INT(1, bitwise_complement(0));
    CHECK_INT(0, bitwise_complement(1));
}
