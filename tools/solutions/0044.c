//// h
/* Returns whether p matches all of s; '?' is any character and '*' is any text, also an empty one. */
bool is_match(const char *s, const char *p);
//// v1
bool is_match(const char *s, const char *p) {
    int m = (int)strlen(s), n = (int)strlen(p);
    bool (*dp)[n + 1] = xcalloc((size_t)m + 1, sizeof *dp); /* dp[i][j]: the first j of p match the first i of s */
    dp[0][0] = true;
    for (int j = 1; j <= n && p[j - 1] == '*'; j++) dp[0][j] = true;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            char c = p[j - 1];
            if (c == '*') dp[i][j] = dp[i][j - 1] || dp[i - 1][j];
            else dp[i][j] = (c == '?' || c == s[i - 1]) && dp[i - 1][j - 1];
        }
    }
    bool result = dp[m][n];
    free(dp);
    return result;
}
//// v2
bool is_match(const char *s, const char *p) {
    const char *star = NULL, *mark = s; /* the last star, and where the text after its match begins */
    while (*s) {
        if (*p == '*') {
            star = p++;
            mark = s;
        } else if (*p == '?' || *p == *s) {
            s++;
            p++;
        } else if (star) { /* let the star take one character more */
            p = star + 1;
            s = ++mark;
        } else {
            return false;
        }
    }
    while (*p == '*') p++;
    return *p == '\0';
}
//// test
TEST(matches) {
    CHECK(!is_match("aa", "a"));
    CHECK(is_match("aa", "*"));
    CHECK(!is_match("cb", "?a"));
    CHECK(is_match("adceb", "*a*b"));
    CHECK(!is_match("acdcb", "a*c?b"));
    CHECK(is_match("", "*"));
    CHECK(!is_match("abc", ""));
}
