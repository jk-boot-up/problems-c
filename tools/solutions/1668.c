//// h
/* Returns the largest k for which k copies of the word in a row are a substring of the sequence. */
int max_repeating(const char *sequence, const char *word);
//// v1
int max_repeating(const char *sequence, const char *word) {
    int k = 0;
    StrBuf pattern = {0};
    sb_str(&pattern, word);
    for (; strstr(sequence, pattern.data); k++) sb_str(&pattern, word);
    free(pattern.data);
    return k;
}
//// v2
int max_repeating(const char *sequence, const char *word) {
    int n = (int)strlen(sequence), m = (int)strlen(word), best = 0;
    int *border = xcalloc((size_t)m, sizeof *border); /* longest start of the word that is also an end, up to each index */
    int *run = xcalloc((size_t)n + 1, sizeof *run);   /* copies of the word that end after each number of characters */
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && word[i] != word[k]) k = border[k - 1];
        if (word[i] == word[k]) k++;
        border[i] = k;
    }
    for (int end = 1, k = 0; end <= n; end++) { /* k: matched part of the word */
        char c = sequence[end - 1];
        while (k > 0 && (k == m || c != word[k])) k = border[k - 1];
        if (c == word[k]) k++;
        if (k == m) run[end] = run[end - m] + 1;
        best = imax(best, run[end]);
    }
    free(border);
    free(run);
    return best;
}
//// sub
that ended `word.length()` places earlier. => that ended `m` places earlier, the length of the word.
//// test
TEST(examples) {
    CHECK_INT(2, max_repeating("ababc", "ab"));
    CHECK_INT(1, max_repeating("ababc", "ba"));
    CHECK_INT(0, max_repeating("ababc", "ac"));
    CHECK_INT(5, max_repeating("aaabaaaabaaabaaaabaaaabaaaabaaaaba", "aaaba"));
    CHECK_INT(3, max_repeating("baaab", "a"));
}
