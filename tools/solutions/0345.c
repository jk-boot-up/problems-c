//// h
/* Returns s with its vowels in reverse order. The caller frees the result. */
char *reverse_vowels(const char *s);
//// v1
static bool is_vowel(char c) {
    return strchr("aeiouAEIOU", c) != NULL;
}

char *reverse_vowels(const char *s) {
    char *out = copy_str(s), *vowels = xmalloc(strlen(s)); /* a stack */
    int size = 0;
    for (int i = 0; s[i]; i++) {
        if (is_vowel(s[i])) vowels[size++] = s[i];
    }
    for (int i = 0; s[i]; i++) {
        if (is_vowel(s[i])) out[i] = vowels[--size];
    }
    free(vowels);
    return out;
}
//// v2
static bool is_vowel(char c) {
    return strchr("aeiouAEIOU", c) != NULL;
}

char *reverse_vowels(const char *s) {
    char *a = copy_str(s);
    int l = 0, r = (int)strlen(s) - 1;
    while (l < r) {
        if (!is_vowel(a[l])) {
            l++;
        } else if (!is_vowel(a[r])) {
            r--;
        } else {
            char t = a[l];
            a[l++] = a[r];
            a[r--] = t;
        }
    }
    return a;
}
//// test
TEST(reverses) {
    CHECK_STR_FREE("AceCreIm", reverse_vowels("IceCreAm"));
    CHECK_STR_FREE("leotcede", reverse_vowels("leetcode"));
    CHECK_STR_FREE("xyz", reverse_vowels("xyz"));
}
