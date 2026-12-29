//// h
/* Returns how many bits of n are 1. */
int hamming_weight(uint32_t n);
//// v1
int hamming_weight(uint32_t n) {
    int count = 0;
    for (int i = 0; i < 32; i++) count += (n >> i) & 1;
    return count;
}
//// v2
int hamming_weight(uint32_t n) {
    int count = 0;
    while (n != 0) {
        n &= n - 1; /* clears the lowest 1 */
        count++;
    }
    return count;
}
//// test
TEST(counts) {
    CHECK_INT(3, hamming_weight(11));
    CHECK_INT(1, hamming_weight(128));
    CHECK_INT(30, hamming_weight(2147483645));
    CHECK_INT(1, hamming_weight(1));
}
