//// h
/*
 * The first character of the string of zeros and ones may be moved to the end as often as wanted for free. Returns the
 * fewest flips of characters after which no two neighbours are equal.
 */
int min_flips(const char *s);
//// v1
int min_flips(const char *s) {
    int n = (int)strlen(s), best = n;
    for (int r = 0; r < n; r++) {
        int wrong = 0;
        for (int i = 0; i < n; i++) wrong += s[(r + i) % n] - '0' != i % 2;
        best = imin(best, imin(wrong, n - wrong));
    }
    return best;
}
//// v2
int min_flips(const char *s) {
    int n = (int)strlen(s), wrong = 0; /* characters that do not fit 0101... */
    for (int i = 0; i < n; i++) wrong += s[i] - '0' != i % 2;
    int best = imin(wrong, n - wrong);
    for (int i = 0; i < n; i++) {
        int bit = s[i] - '0';
        wrong -= bit != i % 2;
        wrong += bit != (i + n) % 2;
        best = imin(best, imin(wrong, n - wrong));
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, min_flips("111000"));
    CHECK_INT(0, min_flips("010"));
    CHECK_INT(1, min_flips("1110"));
    CHECK_INT(0, min_flips("01001"));
    CHECK_INT(0, min_flips("1"));
}
