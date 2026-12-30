//// h
/*
 * Returns a string with the letters, in any order, that occur in all n words; a letter that occurs k times in every word
 * appears k times. The caller frees the result.
 */
char *common_chars(char *const *words, int n);
//// v1
char *common_chars(char *const *words, int n) {
    char **rest = xmalloc((size_t)n * sizeof *rest); /* copies; a crossed out letter becomes '-' */
    for (int i = 0; i < n; i++) rest[i] = copy_str(words[i]);
    StrBuf out = {0};
    for (const char *c = words[0]; *c; c++) {
        bool everywhere = true;
        for (int i = 0; i < n; i++) {
            char *at = strchr(rest[i], *c);
            if (at) *at = '-';
            else everywhere = false;
        }
        if (everywhere) sb_char(&out, *c);
    }
    for (int i = 0; i < n; i++) free(rest[i]);
    free(rest);
    return sb_take(&out);
}
//// v2
char *common_chars(char *const *words, int n) {
    int common[26];
    for (int i = 0; i < 26; i++) common[i] = INT_MAX;
    for (int w = 0; w < n; w++) {
        int count[26] = {0};
        for (const char *c = words[w]; *c; c++) count[*c - 'a']++;
        for (int i = 0; i < 26; i++) common[i] = imin(common[i], count[i]);
    }
    StrBuf out = {0};
    for (int i = 0; i < 26; i++) {
        for (int k = 0; k < common[i]; k++) sb_char(&out, (char)('a' + i));
    }
    return sb_take(&out);
}
//// test
/* Returns the common letters in alphabetical order. */
static char *solve(char *const *words, int n) {
    char *out = common_chars(words, n);
    qsort(out, strlen(out), 1, cmp_char);
    return out;
}

TEST(examples) {
    CHECK_STR_FREE("ell", solve(STRS("bella", "label", "roller")));
    CHECK_STR_FREE("co", solve(STRS("cool", "lock", "cook")));
    CHECK_STR_FREE("", solve(STRS("a", "b")));
    CHECK_STR_FREE("aab", solve(STRS("aab")));
}
