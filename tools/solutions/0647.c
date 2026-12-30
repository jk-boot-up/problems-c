//// h
/* Returns how many substrings of s read the same both ways; equal texts at different places count separately. */
int count_substrings(const char *s);
//// v1
int count_substrings(const char *s) {
    int n = (int)strlen(s), count = 0;
    bool (*pal)[n] = xcalloc((size_t)n, sizeof *pal); /* pal[i][j]: s[i..j] is a palindrome */
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i; j < n; j++) {
            pal[i][j] = s[i] == s[j] && (j - i < 3 || pal[i + 1][j - 1]);
            if (pal[i][j]) count++;
        }
    }
    free(pal);
    return count;
}
//// v2
int count_substrings(const char *s) {
    int n = (int)strlen(s), count = 0;
    for (int c = 0; c < 2 * n - 1; c++) { /* the letters and the gaps between them */
        int l = c / 2, r = l + c % 2;
        while (l >= 0 && r < n && s[l] == s[r]) {
            count++;
            l--;
            r++;
        }
    }
    return count;
}
//// test
TEST(counts) {
    CHECK_INT(3, count_substrings("abc"));
    CHECK_INT(6, count_substrings("aaa"));
    CHECK_INT(1, count_substrings("a"));
    CHECK_INT(6, count_substrings("abba"));
}
