//// h
/* Returns n with its 32 bits in reverse order. */
uint32_t reverse_bits(uint32_t n);
//// v1
uint32_t reverse_bits(uint32_t n) {
    n = (n >> 16) | (n << 16);
    n = ((n & 0xff00ff00) >> 8) | ((n & 0x00ff00ff) << 8);
    n = ((n & 0xf0f0f0f0) >> 4) | ((n & 0x0f0f0f0f) << 4);
    n = ((n & 0xcccccccc) >> 2) | ((n & 0x33333333) << 2);
    n = ((n & 0xaaaaaaaa) >> 1) | ((n & 0x55555555) << 1);
    return n;
}
//// v2
uint32_t reverse_bits(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result = (result << 1) | (n & 1);
        n >>= 1;
    }
    return result;
}
//// sub
(in Java it arrives in an `int`, so the top bit may be the sign bit) => (in C a `uint32_t`)
//// test
TEST(example1) {
    CHECK_INT(964176192, reverse_bits(43261596));
}

TEST(high_bit) {
    CHECK_INT(3221225471, reverse_bits(4294967293));
}

TEST(one) {
    CHECK_INT(2147483648, reverse_bits(1));
}
