//// h
/* Returns the index of the first occurrence of needle in haystack, or -1. */
int str_str(const char *haystack, const char *needle);
//// v1
int str_str(const char *haystack, const char *needle) {
    int n = (int)strlen(haystack), m = (int)strlen(needle);
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && haystack[i + j] == needle[j]) {
            j++;
        }
        if (j == m) {
            return i;
        }
    }
    return -1;
}
//// v2
int str_str(const char *haystack, const char *needle) {
    int n = (int)strlen(haystack), m = (int)strlen(needle);
    int *lps = xcalloc((size_t)m, sizeof *lps); /* longest proper prefix of needle[0..i] that is also its suffix */
    for (int i = 1, len = 0; i < m; ) {
        if (needle[i] == needle[len]) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }
    int found = -1;
    for (int i = 0, j = 0; i < n && found < 0; ) {
        if (haystack[i] == needle[j]) {
            i++;
            j++;
            if (j == m) {
                found = i - m;
            }
        } else if (j > 0) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }
    free(lps);
    return found;
}
//// test
TEST(finds) {
    CHECK_INT(0, str_str("sadbutsad", "sad"));
    CHECK_INT(-1, str_str("leetcode", "leeto"));
    CHECK_INT(3, str_str("aaaaab", "aab"));
    CHECK_INT(2, str_str("abc", "c"));
    CHECK_INT(4, str_str("mississippi", "issip"));
}
