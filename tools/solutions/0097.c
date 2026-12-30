//// h
/* Returns whether s3 can be made by mixing s1 and s2 without changing the order inside either of them. */
bool is_interleave(const char *s1, const char *s2, const char *s3);
//// v1
bool is_interleave(const char *s1, const char *s2, const char *s3) {
    int m = (int)strlen(s1), n = (int)strlen(s2);
    if (m + n != (int)strlen(s3)) return false;
    bool (*ok)[n + 1] = xcalloc((size_t)m + 1, sizeof *ok); /* ok[i][j]: the first i and j letters make i + j of s3 */
    ok[0][0] = true;
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i > 0 && ok[i - 1][j] && s1[i - 1] == s3[i + j - 1]) ok[i][j] = true;
            if (j > 0 && ok[i][j - 1] && s2[j - 1] == s3[i + j - 1]) ok[i][j] = true;
        }
    }
    bool result = ok[m][n];
    free(ok);
    return result;
}
//// v2
bool is_interleave(const char *s1, const char *s2, const char *s3) {
    int m = (int)strlen(s1), n = (int)strlen(s2);
    if (m + n != (int)strlen(s3)) return false;
    bool *ok = xcalloc((size_t)n + 1, sizeof *ok);
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 && j == 0) {
                ok[j] = true;
                continue;
            }
            bool from_s1 = i > 0 && ok[j] && s1[i - 1] == s3[i + j - 1];
            bool from_s2 = j > 0 && ok[j - 1] && s2[j - 1] == s3[i + j - 1];
            ok[j] = from_s1 || from_s2;
        }
    }
    bool result = ok[n];
    free(ok);
    return result;
}
//// test
TEST(examples) {
    CHECK(is_interleave("aabcc", "dbbca", "aadbbcbcac"));
    CHECK(!is_interleave("aabcc", "dbbca", "aadbbbaccc"));
    CHECK(is_interleave("", "", ""));
}

TEST(length_mismatch) {
    CHECK(!is_interleave("a", "b", "a"));
}
