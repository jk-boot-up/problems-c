//// h
/*
 * n of n + m dice rolls are missing; the average of all rolls is mean. Writes possible values of the missing ones to out, or
 * returns false if there are none.
 */
bool missing_rolls(const int *rolls, int m, int mean, int n, int *out);
//// v1
bool missing_rolls(const int *rolls, int m, int mean, int n, int *out) {
    int missing = mean * (n + m);
    for (int i = 0; i < m; i++) missing -= rolls[i];
    for (int i = 0; i < n; i++) {
        out[i] = imin(6, missing - (n - 1 - i));
        if (out[i] < 1) return false;
        missing -= out[i];
    }
    return missing == 0;
}
//// v2
bool missing_rolls(const int *rolls, int m, int mean, int n, int *out) {
    int missing = mean * (n + m);
    for (int i = 0; i < m; i++) missing -= rolls[i];
    if (missing < n || missing > 6 * n) return false;
    for (int i = 0; i < n; i++) out[i] = missing / n + (i < missing % n);
    return true;
}
//// test
TEST(examples) {
    int out[4];
    CHECK(missing_rolls(INTS(3, 2, 4, 3), 4, 2, out));
    CHECK_ARR(out, 2, 6, 6);
    CHECK(missing_rolls(INTS(1, 5, 6), 3, 4, out));
    CHECK_INT(9, out[0] + out[1] + out[2] + out[3]);
    for (int i = 0; i < 4; i++) CHECK(out[i] >= 1 && out[i] <= 6);
    CHECK(!missing_rolls(INTS(1, 2, 3, 4), 6, 4, out));
    CHECK(!missing_rolls(INTS(6, 6, 6), 3, 1, out));
}
