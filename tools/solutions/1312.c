//// h
/* Returns the fewest letters to insert anywhere into s to make it a palindrome. */
int min_insertions(const char *s);
//// v1
int min_insertions(const char *s) {
    int n = (int)strlen(s);
    int (*common)[n + 1] = xcalloc((size_t)n + 1, sizeof *common); /* for the first i letters of s and j of the reverse */
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            common[i][j] = s[i - 1] == s[n - j] ? common[i - 1][j - 1] + 1 : imax(common[i - 1][j], common[i][j - 1]);
        }
    }
    int result = n - common[n][n];
    free(common);
    return result;
}
//// v2
int min_insertions(const char *s) {
    int n = (int)strlen(s), *steps = xcalloc((size_t)n, sizeof *steps);
    for (int i = n - 1; i >= 0; i--) {
        int diagonal = 0; /* steps(i + 1, j - 1) */
        for (int j = i + 1; j < n; j++) {
            int old = steps[j];
            steps[j] = s[i] == s[j] ? diagonal : 1 + imin(old, steps[j - 1]);
            diagonal = old;
        }
    }
    int result = steps[n - 1];
    free(steps);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(0, min_insertions("zzazz"));
    CHECK_INT(2, min_insertions("mbadm"));
    CHECK_INT(5, min_insertions("leetcode"));
    CHECK_INT(0, min_insertions("a"));
}
