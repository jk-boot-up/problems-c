//// h
/* Returns the largest distance between two neighbouring 1 bits of n (n >= 1), or 0 if there is only one. */
int binary_gap(int n);
//// v1
int binary_gap(int n) {
    int best = 0, last = -1;
    for (int at = 0; at < 31; at++) {
        if ((n >> at & 1) == 0) continue;
        if (last >= 0) best = imax(best, at - last);
        last = at;
    }
    return best;
}
//// v2
int binary_gap(int n) {
    int best = 0, last = __builtin_ctz((unsigned)n); /* the number of zeros behind the last 1 */
    for (n &= n - 1; n != 0; n &= n - 1) {
        int at = __builtin_ctz((unsigned)n);
        best = imax(best, at - last);
        last = at;
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, binary_gap(22));
    CHECK_INT(0, binary_gap(8));
    CHECK_INT(2, binary_gap(5));
    CHECK_INT(1, binary_gap(6));
}
