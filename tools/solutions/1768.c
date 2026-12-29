//// h
/* Takes letters from both words in turn; the rest of the longer word follows at the end. The caller frees the result. */
char *merge_alternately(const char *word1, const char *word2);
//// v1
char *merge_alternately(const char *word1, const char *word2) {
    StrBuf out = {0};
    while (*word1 || *word2) {
        if (*word1) sb_char(&out, *word1++);
        if (*word2) sb_char(&out, *word2++);
    }
    return sb_take(&out);
}
//// v2
char *merge_alternately(const char *word1, const char *word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    StrBuf out = {0};
    for (int i = 0; i < imax(m, n); i++) {
        if (i < m) sb_char(&out, word1[i]);
        if (i < n) sb_char(&out, word2[i]);
    }
    return sb_take(&out);
}
//// test
TEST(merges) {
    CHECK_STR_FREE("apbqcr", merge_alternately("abc", "pqr"));
    CHECK_STR_FREE("apbqrs", merge_alternately("ab", "pqrs"));
    CHECK_STR_FREE("apbqcd", merge_alternately("abcd", "pq"));
}
