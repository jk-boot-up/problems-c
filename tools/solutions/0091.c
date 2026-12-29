//// h
/* Returns in how many ways the digits can be read as letters, where 1 is A and 26 is Z. */
int num_decodings(const char *s);
//// v1
int num_decodings(const char *s) {
    if (*s == '\0') return 1;
    if (*s == '0') return 0;
    int ways = num_decodings(s + 1);
    if (s[1] && (s[0] - '0') * 10 + (s[1] - '0') <= 26) ways += num_decodings(s + 2);
    return ways;
}
//// v2
int num_decodings(const char *s) {
    int prev2 = 1, prev1 = s[0] == '0' ? 0 : 1;
    for (int i = 1; s[i]; i++) {
        int cur = 0;
        if (s[i] != '0') cur += prev1;
        int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
        if (two >= 10 && two <= 26) cur += prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}
//// test
TEST(counts) {
    CHECK_INT(2, num_decodings("12"));
    CHECK_INT(3, num_decodings("226"));
    CHECK_INT(0, num_decodings("06"));
    CHECK_INT(1, num_decodings("10"));
    CHECK_INT(1, num_decodings("2101"));
    CHECK_INT(2, num_decodings("11106"));
}
