//// h
/* Returns how often a must be repeated at least so that b is a substring of the result, or -1. */
int repeated_string_match(const char *a, const char *b);
//// v1
int repeated_string_match(const char *a, const char *b) {
    int copies = (int)((strlen(b) + strlen(a) - 1) / strlen(a));
    StrBuf text = {0};
    for (int i = 0; i < copies; i++) sb_str(&text, a);
    int needed = -1;
    if (strstr(text.data, b)) {
        needed = copies;
    } else {
        sb_str(&text, a);
        if (strstr(text.data, b)) needed = copies + 1;
    }
    free(text.data);
    return needed;
}
//// v2
int repeated_string_match(const char *a, const char *b) {
    int n = (int)strlen(a), m = (int)strlen(b), result = -1;
    int *border = xcalloc((size_t)m, sizeof *border); /* longest start of b that is also an end, up to each index */
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && b[i] != b[k]) k = border[k - 1];
        if (b[i] == b[k]) k++;
        border[i] = k;
    }
    for (int i = 0, k = 0; i - k < n && result < 0; i++) { /* k: matched part of b */
        char c = a[i % n];
        while (k > 0 && c != b[k]) k = border[k - 1];
        if (c == b[k]) k++;
        if (k == m) result = i / n + 1;
    }
    free(border);
    return result;
}
//// sub
`contains` in the worst case. => `strstr` in the worst case.
//// test
TEST(examples) {
    CHECK_INT(3, repeated_string_match("abcd", "cdabcdab"));
    CHECK_INT(2, repeated_string_match("a", "aa"));
    CHECK_INT(-1, repeated_string_match("abc", "wxyz"));
    CHECK_INT(4, repeated_string_match("abc", "cabcabca"));
    CHECK_INT(1, repeated_string_match("abc", "b"));
    CHECK_INT(-1, repeated_string_match("aaab", "bb"));
}
