//// h
/*
 * Returns copies of all words of words1 (m words) that contain every letter of each word of words2 (n words) at least as
 * often as this word does. The caller frees them.
 */
StrVec word_subsets(char *const *words1, int m, char *const *words2, int n);
//// v1
StrVec word_subsets(char *const *words1, int m, char *const *words2, int n) {
    StrVec out = {0};
    for (int i = 0; i < m; i++) {
        int count[26] = {0};
        for (const char *c = words1[i]; *c; c++) count[*c - 'a']++;
        bool universal = true;
        for (int j = 0; j < n && universal; j++) {
            int left[26];
            memcpy(left, count, sizeof left);
            for (const char *c = words2[j]; *c && universal; c++) universal = --left[*c - 'a'] >= 0;
        }
        if (universal) strvec_push(&out, copy_str(words1[i]));
    }
    return out;
}
//// v2
static void count_letters(const char *word, int count[26]) {
    memset(count, 0, 26 * sizeof *count);
    for (; *word; word++) count[*word - 'a']++;
}

StrVec word_subsets(char *const *words1, int m, char *const *words2, int n) {
    int needed[26] = {0}, count[26];
    for (int j = 0; j < n; j++) {
        count_letters(words2[j], count);
        for (int c = 0; c < 26; c++) needed[c] = imax(needed[c], count[c]);
    }
    StrVec out = {0};
    for (int i = 0; i < m; i++) {
        count_letters(words1[i], count);
        int c = 0;
        while (c < 26 && count[c] >= needed[c]) c++;
        if (c == 26) strvec_push(&out, copy_str(words1[i]));
    }
    return out;
}
//// test
TEST(examples) {
    CHECK_STRVEC("[facebook,google,leetcode]",
                 word_subsets(STRS("amazon", "apple", "facebook", "google", "leetcode"), STRS("e", "o")));
    CHECK_STRVEC("[leetcode]", word_subsets(STRS("amazon", "apple", "facebook", "google", "leetcode"), STRS("lc", "eo")));
    CHECK_STRVEC("[cccbb]", word_subsets(STRS("acaac", "cccbb", "aacbb", "caacc", "bcbbb"), STRS("c", "cc", "b")));
}
