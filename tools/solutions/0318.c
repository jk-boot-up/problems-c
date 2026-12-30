//// h
/* Returns the largest product of the lengths of two words that have no letter in common, or 0. */
int max_product(char *const *words, int n);
//// v1
int max_product(char *const *words, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int product = (int)(strlen(words[i]) * strlen(words[j]));
            if (product > best && !strpbrk(words[i], words[j])) best = product; /* strpbrk finds a common letter */
        }
    }
    return best;
}
//// v2
int max_product(char *const *words, int n) {
    int *mask = xcalloc((size_t)n, sizeof *mask), best = 0; /* one bit per letter of a word */
    for (int i = 0; i < n; i++) {
        for (const char *c = words[i]; *c; c++) mask[i] |= 1 << (*c - 'a');
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((mask[i] & mask[j]) == 0) best = imax(best, (int)(strlen(words[i]) * strlen(words[j])));
        }
    }
    free(mask);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(16, max_product(STRS("abcw", "baz", "foo", "bar", "xtfn", "abcdef")));
    CHECK_INT(4, max_product(STRS("a", "ab", "abc", "d", "cd", "bcd", "abcd")));
    CHECK_INT(0, max_product(STRS("a", "aa", "aaa", "aaaa")));
}
