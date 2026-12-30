//// h
/* Returns how many letters must be deleted from the two words together to make them equal. */
int min_distance(const char *word1, const char *word2);
//// v1
int min_distance(const char *word1, const char *word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    int (*deletions)[n + 1] = xmalloc(((size_t)m + 1) * sizeof *deletions); /* for the first i and j letters */
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) deletions[i][j] = i + j;
            else if (word1[i - 1] == word2[j - 1]) deletions[i][j] = deletions[i - 1][j - 1];
            else deletions[i][j] = 1 + imin(deletions[i - 1][j], deletions[i][j - 1]);
        }
    }
    int result = deletions[m][n];
    free(deletions);
    return result;
}
//// v2
int min_distance(const char *word1, const char *word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    int *dp = xcalloc((size_t)n + 1, sizeof *dp); /* longest common subsequence with the first j letters of word2 */
    for (int i = 1; i <= m; i++) {
        int diag = 0;
        for (int j = 1; j <= n; j++) {
            int up = dp[j];
            dp[j] = word1[i - 1] == word2[j - 1] ? diag + 1 : imax(dp[j], dp[j - 1]);
            diag = up;
        }
    }
    int common = dp[n];
    free(dp);
    return m + n - 2 * common;
}
//// test
TEST(deletions) {
    CHECK_INT(2, min_distance("sea", "eat"));
    CHECK_INT(4, min_distance("leetcode", "etco"));
    CHECK_INT(0, min_distance("a", "a"));
    CHECK_INT(6, min_distance("abc", "def"));
    CHECK_INT(2, min_distance("abcde", "ace"));
}
