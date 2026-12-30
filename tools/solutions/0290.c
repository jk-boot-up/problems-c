//// h
/* Returns whether the words of s follow the pattern, one word per letter and one letter per word. */
bool word_pattern(const char *pattern, const char *s);
//// v1
bool word_pattern(const char *pattern, const char *s) {
    char *copy = copy_str(s); /* strtok writes into its input */
    char **words = xmalloc((strlen(s) / 2 + 1) * sizeof *words);
    int n = 0;
    for (char *w = strtok(copy, " "); w; w = strtok(NULL, " ")) words[n++] = w;
    bool ok = n == (int)strlen(pattern);
    for (int i = 0; i < n && ok; i++) {
        int first = 0; /* where the word appears first */
        while (strcmp(words[first], words[i]) != 0) first++;
        ok = strchr(pattern, pattern[i]) - pattern == first;
    }
    free(words);
    free(copy);
    return ok;
}
//// v2
bool word_pattern(const char *pattern, const char *s) {
    char *copy = copy_str(s); /* strtok writes into its input */
    const char *letter_to_word[26] = {NULL};
    StrMap word_to_letter = {0};
    bool ok = true;
    for (char *w = strtok(copy, " "); ok && (w || *pattern); w = strtok(NULL, " "), pattern++) {
        if (!w || !*pattern) { /* one of them is longer */
            ok = false;
            break;
        }
        const char **word = &letter_to_word[*pattern - 'a'];
        if (!*word) *word = w;
        long long *letter = smap_at(&word_to_letter, w);
        if (!*letter) *letter = *pattern;
        ok = strcmp(*word, w) == 0 && *letter == *pattern;
    }
    smap_free(&word_to_letter);
    free(copy);
    return ok;
}
//// test
TEST(checks) {
    CHECK(word_pattern("abba", "dog cat cat dog"));
    CHECK(!word_pattern("abba", "dog cat cat fish"));
    CHECK(!word_pattern("aaaa", "dog cat cat dog"));
    CHECK(!word_pattern("abba", "dog dog dog dog"));
    CHECK(!word_pattern("ab", "dog"));
}
