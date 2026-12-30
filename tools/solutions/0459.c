//// h
/* Returns whether s consists of a shorter text that is repeated at least twice. */
bool repeated_substring_pattern(const char *s);
//// v1
bool repeated_substring_pattern(const char *s) {
    size_t n = strlen(s);
    char *doubled = xmalloc(2 * n + 1);
    memcpy(doubled, s, n);
    memcpy(doubled + n, s, n);
    doubled[2 * n - 1] = '\0'; /* without the last letter; the first one is skipped below */
    bool found = strstr(doubled + 1, s) != NULL;
    free(doubled);
    return found;
}
//// v2
bool repeated_substring_pattern(const char *s) {
    int n = (int)strlen(s);
    int *lps = xcalloc((size_t)n, sizeof *lps); /* longest border of each beginning */
    for (int i = 1, len = 0; i < n;) {
        if (s[i] == s[len]) lps[i++] = ++len;
        else if (len > 0) len = lps[len - 1];
        else lps[i++] = 0;
    }
    int border = lps[n - 1];
    free(lps);
    return border > 0 && n % (n - border) == 0;
}
//// sub
`String.contains` worst case => `strstr` worst case
//// test
TEST(check) {
    CHECK(repeated_substring_pattern("abab"));
    CHECK(!repeated_substring_pattern("aba"));
    CHECK(repeated_substring_pattern("abcabcabcabc"));
    CHECK(!repeated_substring_pattern("a"));
    CHECK(repeated_substring_pattern("aa"));
    CHECK(!repeated_substring_pattern("abac"));
    CHECK(repeated_substring_pattern("abaababaab"));
    CHECK(!repeated_substring_pattern("aabaaba"));
}
