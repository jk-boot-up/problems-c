//// h
/* Returns the most vowels among any k neighbouring letters of s (lowercase). */
int max_vowels(const char *s, int k);
//// v1
int max_vowels(const char *s, int k) {
    int n = (int)strlen(s), best = 0;
    for (int start = 0; start + k <= n; start++) {
        int count = 0;
        for (int i = start; i < start + k; i++) count += strchr("aeiou", s[i]) != NULL;
        best = imax(best, count);
    }
    return best;
}
//// v2
static int vowel(char c) {
    return strchr("aeiou", c) != NULL;
}

int max_vowels(const char *s, int k) {
    int count = 0, best = 0;
    for (int i = 0; s[i]; i++) {
        count += vowel(s[i]);
        if (i >= k) count -= vowel(s[i - k]);
        best = imax(best, count);
    }
    return best;
}
//// test
TEST(counts) {
    CHECK_INT(3, max_vowels("abciiidef", 3));
    CHECK_INT(2, max_vowels("aeiou", 2));
    CHECK_INT(2, max_vowels("leetcode", 3));
    CHECK_INT(0, max_vowels("rhythms", 4));
}
