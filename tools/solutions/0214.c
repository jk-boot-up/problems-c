//// h
/* Returns the shortest palindrome that results from adding letters in front of s. The caller frees it. */
char *shortest_palindrome(const char *s);
//// v1
static bool palindrome(const char *s, int end) {
    for (int i = 0, j = end - 1; i < j; i++, j--) {
        if (s[i] != s[j]) return false;
    }
    return true;
}

char *shortest_palindrome(const char *s) {
    int n = (int)strlen(s), end = n;
    while (end > 0 && !palindrome(s, end)) end--;
    char *result = xmalloc((size_t)(2 * n - end) + 1);
    for (int i = 0; i < n - end; i++) result[i] = s[n - 1 - i];
    strcpy(result + n - end, s);
    return result;
}
//// v2
char *shortest_palindrome(const char *s) {
    int n = (int)strlen(s), length = 2 * n + 1;
    char *t = xmalloc((size_t)length); /* s, '#' and s reversed */
    memcpy(t, s, (size_t)n);
    t[n] = '#';
    for (int i = 0; i < n; i++) t[n + 1 + i] = s[n - 1 - i];
    int *fail = xcalloc((size_t)length, sizeof *fail);
    for (int i = 1, k = 0; i < length; i++) {
        while (k > 0 && t[i] != t[k]) k = fail[k - 1];
        if (t[i] == t[k]) k++;
        fail[i] = k;
    }
    int added = n - fail[length - 1];
    char *result = xmalloc((size_t)(added + n) + 1);
    memcpy(result, t + n + 1, (size_t)added);
    strcpy(result + added, s);
    free(t);
    free(fail);
    return result;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("aaacecaaa", shortest_palindrome("aacecaaa"));
    CHECK_STR_FREE("dcbabcd", shortest_palindrome("abcd"));
    CHECK_STR_FREE("", shortest_palindrome(""));
    CHECK_STR_FREE("aba", shortest_palindrome("aba"));
    CHECK_STR_FREE("aaa", shortest_palindrome("aaa"));
}
