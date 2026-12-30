//// h
/* Returns the fewest cuts that split s into palindromes. */
int min_cut(const char *s);
//// v1
static bool is_palindrome(const char *s, int i, int j) {
    while (i < j) {
        if (s[i++] != s[j--]) return false;
    }
    return true;
}

int min_cut(const char *s) {
    int n = (int)strlen(s), best = INT_MAX;
    if (is_palindrome(s, 0, n - 1)) return 0;
    for (int end = 0; end < n - 1; end++) {
        if (is_palindrome(s, 0, end)) best = imin(best, 1 + min_cut(s + end + 1));
    }
    return best;
}
//// v2
int min_cut(const char *s) {
    int n = (int)strlen(s);
    int *cuts = xmalloc((size_t)(n + 1) * sizeof *cuts); /* cuts[i]: fewest for the first i letters */
    for (int i = 0; i <= n; i++) cuts[i] = i - 1;
    for (int middle = 0; middle < n; middle++) {
        for (int even = 0; even <= 1; even++) { /* the middle is one letter or a pair */
            for (int l = middle, r = middle + even; l >= 0 && r < n && s[l] == s[r]; l--, r++) {
                cuts[r + 1] = imin(cuts[r + 1], cuts[l] + 1);
            }
        }
    }
    int result = cuts[n];
    free(cuts);
    return result;
}
//// test
TEST(cuts) {
    CHECK_INT(1, min_cut("aab"));
    CHECK_INT(0, min_cut("a"));
    CHECK_INT(1, min_cut("ab"));
    CHECK_INT(0, min_cut("abccba"));
    CHECK_INT(1, min_cut("abacdc"));
}
