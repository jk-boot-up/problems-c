//// h
/* Returns the length of the longest palindrome that can be made from the non-empty s by deleting characters. */
int longest_palindrome_subseq(const char *s);
//// v1
static int longest(const char *s, int i, int j) {
    if (i > j) return 0;
    if (i == j) return 1;
    if (s[i] == s[j]) return longest(s, i + 1, j - 1) + 2;
    return imax(longest(s, i + 1, j), longest(s, i, j - 1));
}

int longest_palindrome_subseq(const char *s) {
    return longest(s, 0, (int)strlen(s) - 1);
}
//// v2
int longest_palindrome_subseq(const char *s) {
    int n = (int)strlen(s);
    int (*dp)[n] = xcalloc((size_t)n, sizeof *dp); /* dp[i][j] = the answer for s[i..j] */
    for (int i = n - 1; i >= 0; i--) {
        dp[i][i] = 1;
        for (int j = i + 1; j < n; j++) {
            dp[i][j] = s[i] == s[j] ? dp[i + 1][j - 1] + 2 : imax(dp[i + 1][j], dp[i][j - 1]);
        }
    }
    int result = dp[0][n - 1];
    free(dp);
    return result;
}
//// test
TEST(lengths) {
    CHECK_INT(4, longest_palindrome_subseq("bbbab"));
    CHECK_INT(2, longest_palindrome_subseq("cbbd"));
    CHECK_INT(1, longest_palindrome_subseq("a"));
    CHECK_INT(5, longest_palindrome_subseq("character"));
}
