//// h
/*
 * Returns the string with its vowels sorted by their ASCII values; all other letters keep their places. The caller frees it.
 */
char *sort_vowels(const char *s);
//// v1
static bool is_vowel(char c) { return strchr("aeiouAEIOU", c); }

char *sort_vowels(const char *s) {
    char *out = copy_str(s), *vowels = xmalloc(strlen(s) + 1);
    size_t size = 0, next = 0;
    for (int i = 0; s[i]; i++) {
        if (is_vowel(s[i])) vowels[size++] = s[i];
    }
    qsort(vowels, size, 1, cmp_char);
    for (int i = 0; s[i]; i++) {
        if (is_vowel(s[i])) out[i] = vowels[next++];
    }
    free(vowels);
    return out;
}
//// v2
char *sort_vowels(const char *s) {
    static const char vowels[] = "AEIOUaeiou";
    int count[10] = {0}, next = 0;
    for (int i = 0; s[i]; i++) {
        const char *vowel = strchr(vowels, s[i]);
        if (vowel) count[vowel - vowels]++;
    }
    char *out = copy_str(s);
    for (int i = 0; out[i]; i++) {
        if (!strchr(vowels, out[i])) continue;
        while (count[next] == 0) next++;
        out[i] = vowels[next];
        count[next]--;
    }
    return out;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("lEOtcede", sort_vowels("lEetcOde"));
    CHECK_STR_FREE("lYmpH", sort_vowels("lYmpH"));
    CHECK_STR_FREE("Aaeu", sort_vowels("uaeA"));
}
