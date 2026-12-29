//// h
/* Returns how many bits of the positive numbers a and b must be turned so that a OR b is c. */
int min_flips(int a, int b, int c);
//// v1
int min_flips(int a, int b, int c) {
    int flips = 0;
    for (int i = 0; i < 31; i++) {
        int x = a >> i & 1, y = b >> i & 1, z = c >> i & 1;
        if (z == 1) flips += (x | y) == 0;
        else flips += x + y;
    }
    return flips;
}
//// v2
static int count_ones(int x) {
    int ones = 0;
    for (; x != 0; x &= x - 1) ones++; /* removes the lowest 1 */
    return ones;
}

int min_flips(int a, int b, int c) {
    return count_ones((a | b) ^ c) + count_ones(a & b & ~c);
}
//// test
TEST(flips) {
    CHECK_INT(3, min_flips(2, 6, 5));
    CHECK_INT(1, min_flips(4, 2, 7));
    CHECK_INT(0, min_flips(1, 2, 3));
}
//// sub
a few processor instructions. => at most 31 steps per number, one per bit.
