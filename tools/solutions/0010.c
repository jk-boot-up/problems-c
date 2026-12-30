//// h
/* Returns whether p matches all of s; '.' is any character and 'x*' is any number of x. */
bool is_match(const char *s, const char *p);
//// v1
bool is_match(const char *s, const char *p) {
    if (*p == '\0') return *s == '\0';
    bool first = *s && (*p == '.' || *p == *s);
    if (p[1] == '*') return is_match(s, p + 2) || (first && is_match(s + 1, p));
    return first && is_match(s + 1, p + 1);
}
//// v2
bool is_match(const char *s, const char *p) {
    int m = (int)strlen(s), n = (int)strlen(p);
    bool (*dp)[n + 1] = xcalloc((size_t)m + 1, sizeof *dp); /* dp[i][j]: p from j on matches s from i on */
    dp[m][n] = true;
    for (int i = m; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            bool first = i < m && (p[j] == s[i] || p[j] == '.');
            if (p[j + 1] == '*') {
                dp[i][j] = dp[i][j + 2] || (first && dp[i + 1][j]);
            } else {
                dp[i][j] = first && dp[i + 1][j + 1];
            }
        }
    }
    bool result = dp[0][0];
    free(dp);
    return result;
}
//// test
TEST(matches) {
    CHECK(!is_match("aa", "a"));
    CHECK(is_match("aa", "a*"));
    CHECK(is_match("ab", ".*"));
    CHECK(is_match("aab", "c*a*b"));
    CHECK(!is_match("mississippi", "mis*is*p*."));
    CHECK(!is_match("ab", ".*c"));
}
