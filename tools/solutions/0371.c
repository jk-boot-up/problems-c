//// h
/* Returns a + b without using + or -. */
int get_sum(int a, int b);
//// v1
int get_sum(int a, int b) {
    unsigned sum = 0, carry = 0;
    for (unsigned mask = 1; mask != 0; mask <<= 1) {
        unsigned x = (unsigned)a & mask, y = (unsigned)b & mask;
        sum |= x ^ y ^ carry;
        carry = ((x & y) | (x & carry) | (y & carry)) << 1;
    }
    return (int)sum;
}
//// v2
int get_sum(int a, int b) {
    unsigned sum = (unsigned)a, carry = (unsigned)b;
    while (carry != 0) {
        unsigned next = (sum & carry) << 1;
        sum ^= carry;
        carry = next;
    }
    return (int)sum;
}
//// sub
(Java ints wrap) => (the code uses `unsigned`, which is allowed to wrap)
//// test
TEST(sums) {
    CHECK_INT(3, get_sum(1, 2));
    CHECK_INT(5, get_sum(2, 3));
    CHECK_INT(0, get_sum(-1, 1));
    CHECK_INT(-20, get_sum(-12, -8));
    CHECK_INT(1, get_sum(1000, -999));
}
