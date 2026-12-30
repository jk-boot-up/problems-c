//// h
/* Returns how many palindromes with at least k letters can be cut out of s without overlap. */
int max_palindromes(const char *s, int k);
//// v1
int max_palindromes(const char *s, int k) {
    int n = (int)strlen(s), *best = xcalloc((size_t)n + 1, sizeof *best); /* best[j]: for the first j letters */
    bool (*palindrome)[n] = xcalloc((size_t)n, sizeof *palindrome);
    for (int j = 0; j < n; j++) {
        best[j + 1] = best[j];
        for (int i = j; i >= 0; i--) {
            palindrome[i][j] = s[i] == s[j] && (j - i < 2 || palindrome[i + 1][j - 1]);
            if (palindrome[i][j] && j - i + 1 >= k) best[j + 1] = imax(best[j + 1], best[i] + 1);
        }
    }
    int result = best[n];
    free(best);
    free(palindrome);
    return result;
}
//// v2
/* Returns whether the letters i to j are a palindrome that does not start in front of open. */
static bool fits(const char *s, int i, int j, int open) {
    if (i < open) return false;
    while (i < j && s[i] == s[j]) i++, j--;
    return i >= j;
}

int max_palindromes(const char *s, int k) {
    int n = (int)strlen(s), count = 0, open = 0; /* the letters from open on are not used yet */
    for (int end = k; end <= n; end++) {
        if (!fits(s, end - k, end - 1, open) && !fits(s, end - k - 1, end - 1, open)) continue;
        count++;
        open = end;
    }
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(2, max_palindromes("abaccdbbd", 3));
    CHECK_INT(0, max_palindromes("adbcda", 2));
    CHECK_INT(3, max_palindromes("abc", 1));
    CHECK_INT(2, max_palindromes("aaaaa", 2));
}
