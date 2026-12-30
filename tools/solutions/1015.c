//// h
/* Returns the length of the smallest number of the form 11...1 that is divisible by k, or -1. */
int smallest_repunit_div_by_k(int k);
//// v1
int smallest_repunit_div_by_k(int k) {
    bool *seen = xcalloc((size_t)k, sizeof *seen);
    int remainder = 1 % k, length = 1;
    while (remainder != 0 && !seen[remainder]) {
        seen[remainder] = true;
        remainder = (10 * remainder + 1) % k;
        length++;
    }
    free(seen);
    return remainder == 0 ? length : -1;
}
//// v2
int smallest_repunit_div_by_k(int k) {
    if (k % 2 == 0 || k % 5 == 0) return -1;
    int remainder = 1 % k, length = 1;
    for (; remainder != 0; length++) remainder = (10 * remainder + 1) % k;
    return length;
}
//// test
TEST(examples) {
    CHECK_INT(1, smallest_repunit_div_by_k(1));
    CHECK_INT(-1, smallest_repunit_div_by_k(2));
    CHECK_INT(3, smallest_repunit_div_by_k(3));
    CHECK_INT(6, smallest_repunit_div_by_k(7));
    CHECK_INT(-1, smallest_repunit_div_by_k(5));
    CHECK_INT(45, smallest_repunit_div_by_k(99999));
}
