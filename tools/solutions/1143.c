//// h
/* Returns the length of the longest text that can be made from both texts by deleting characters. */
int longest_common_subsequence(const char *text1, const char *text2);
//// v1
/* The answer for the first i characters of a and the first j characters of b. */
static int longest(const char *a, int i, const char *b, int j) {
    if (i == 0 || j == 0) return 0;
    if (a[i - 1] == b[j - 1]) return longest(a, i - 1, b, j - 1) + 1;
    return imax(longest(a, i - 1, b, j), longest(a, i, b, j - 1));
}

int longest_common_subsequence(const char *text1, const char *text2) {
    return longest(text1, (int)strlen(text1), text2, (int)strlen(text2));
}
//// v2
int longest_common_subsequence(const char *text1, const char *text2) {
    int m = (int)strlen(text1), n = (int)strlen(text2);
    int (*dp)[n + 1] = xcalloc((size_t)m + 1, sizeof *dp);
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            dp[i][j] = text1[i - 1] == text2[j - 1] ? dp[i - 1][j - 1] + 1 : imax(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    int result = dp[m][n];
    free(dp);
    return result;
}
//// test
TEST(lengths) {
    CHECK_INT(3, longest_common_subsequence("abcde", "ace"));
    CHECK_INT(3, longest_common_subsequence("abc", "abc"));
    CHECK_INT(0, longest_common_subsequence("abc", "def"));
    CHECK_INT(1, longest_common_subsequence("bsbininm", "jmjkbkjkv"));
}
