//// h
/*
 * Returns how often the most frequent part of s occurs that has min_size to max_size letters and at most max_letters
 * different ones.
 */
int max_freq(const char *s, int max_letters, int min_size, int max_size);
//// v1
int max_freq(const char *s, int max_letters, int min_size, int max_size) {
    StrMap seen = {0};
    char *text = xmalloc((size_t)max_size + 1);
    int best = 0;
    for (; *s; s++) {
        int letters = 0; /* one bit per letter */
        for (int j = 0; j < max_size && s[j]; j++) {
            letters |= 1 << (s[j] - 'a');
            if (__builtin_popcount((unsigned)letters) > max_letters) break;
            text[j] = s[j];
            text[j + 1] = '\0';
            if (j + 1 >= min_size) best = imax(best, (int)++*smap_at(&seen, text));
        }
    }
    free(text);
    smap_free(&seen);
    return best;
}
//// v2
int max_freq(const char *s, int max_letters, int min_size, int max_size) {
    (void)max_size;
    StrMap seen = {0};
    char *text = xcalloc((size_t)min_size + 1, 1);
    int count[26] = {0}, different = 0, best = 0;
    for (int i = 0; s[i]; i++) {
        if (count[s[i] - 'a']++ == 0) different++;
        if (i >= min_size && --count[s[i - min_size] - 'a'] == 0) different--;
        if (i < min_size - 1 || different > max_letters) continue;
        memcpy(text, s + i - min_size + 1, (size_t)min_size);
        best = imax(best, (int)++*smap_at(&seen, text));
    }
    free(text);
    smap_free(&seen);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, max_freq("aababcaab", 2, 3, 4));
    CHECK_INT(2, max_freq("aaaa", 1, 3, 3));
    CHECK_INT(3, max_freq("aabcabcab", 2, 2, 3));
    CHECK_INT(0, max_freq("abcde", 2, 3, 3));
}
