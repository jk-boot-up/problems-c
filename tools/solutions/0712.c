//// h
/* Deletes letters from both texts until they are equal. Returns the smallest possible sum of the deleted character codes. */
int minimum_delete_sum(const char *s1, const char *s2);
//// v1
static int sum(const char *s) {
    int total = 0;
    for (; *s; s++) total += *s;
    return total;
}

int minimum_delete_sum(const char *s1, const char *s2) {
    int m = (int)strlen(s1), n = (int)strlen(s2);
    int (*keep)[n + 1] = xcalloc((size_t)m + 1, sizeof *keep); /* most valuable common subsequence of the first i and j letters */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            keep[i][j] = imax(keep[i - 1][j], keep[i][j - 1]);
            if (s1[i - 1] == s2[j - 1]) keep[i][j] = imax(keep[i][j], keep[i - 1][j - 1] + s1[i - 1]);
        }
    }
    int kept = keep[m][n];
    free(keep);
    return sum(s1) + sum(s2) - 2 * kept;
}
//// v2
int minimum_delete_sum(const char *s1, const char *s2) {
    int n = (int)strlen(s2);
    int *dp = xcalloc((size_t)n + 1, sizeof *dp); /* cost for the first j letters of s2 */
    for (int j = 1; j <= n; j++) dp[j] = dp[j - 1] + s2[j - 1];
    for (; *s1; s1++) {
        int diag = dp[0];
        dp[0] += *s1;
        for (int j = 1; j <= n; j++) {
            int up = dp[j];
            dp[j] = *s1 == s2[j - 1] ? diag : imin(up + *s1, dp[j - 1] + s2[j - 1]);
            diag = up;
        }
    }
    int result = dp[n];
    free(dp);
    return result;
}
//// test
TEST(cost) {
    CHECK_INT(231, minimum_delete_sum("sea", "eat"));
    CHECK_INT(403, minimum_delete_sum("delete", "leet"));
    CHECK_INT(0, minimum_delete_sum("a", "a"));
    CHECK_INT(195, minimum_delete_sum("a", "b"));
}
