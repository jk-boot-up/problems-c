//// h
/*
 * A character is 0, 10 or 11. The n bits end with 0. Returns whether the last character is the one with a single bit.
 */
bool is_one_bit_character(const int *bits, int n);
//// v1
bool is_one_bit_character(const int *bits, int n) {
    int i = n - 2;
    while (i >= 0 && bits[i] == 1) i--;
    return (n - i) % 2 == 0;
}
//// v2
bool is_one_bit_character(const int *bits, int n) {
    int i = 0;
    while (i < n - 1) i += bits[i] + 1;
    return i == n - 1;
}
//// test
TEST(examples) {
    CHECK(is_one_bit_character(INTS(1, 0, 0)));
    CHECK(!is_one_bit_character(INTS(1, 1, 1, 0)));
    CHECK(is_one_bit_character(INTS(0)));
    CHECK(!is_one_bit_character(INTS(0, 1, 0)));
}
