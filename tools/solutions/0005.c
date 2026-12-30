//// h
/* Returns the longest substring of the non-empty s that reads the same both ways. The caller frees it. */
char *longest_palindrome(const char *s);
//// v1
char *longest_palindrome(const char *s) {
    int n = (int)strlen(s), best_start = 0, best_len = 1;
    bool (*pal)[n] = xcalloc((size_t)n, sizeof *pal); /* pal[i][j]: s[i..j] is a palindrome */
    for (int len = 1; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            pal[i][j] = s[i] == s[j] && (len < 3 || pal[i + 1][j - 1]);
            if (pal[i][j] && len > best_len) {
                best_len = len;
                best_start = i;
            }
        }
    }
    free(pal);
    return copy_mem(s + best_start, best_len);
}
//// v2
char *longest_palindrome(const char *s) {
    int n = (int)strlen(s), best_start = 0, best_len = 0;
    for (int center = 0; center < 2 * n - 1; center++) { /* the letters and the gaps between them */
        int l = center / 2, r = l + center % 2;
        while (l >= 0 && r < n && s[l] == s[r]) {
            l--;
            r++;
        }
        if (r - l - 1 > best_len) {
            best_len = r - l - 1;
            best_start = l + 1;
        }
    }
    return copy_mem(s + best_start, best_len);
}
//// test
TEST(odd) {
    char *found = longest_palindrome("babad");
    CHECK(strcmp(found, "bab") == 0 || strcmp(found, "aba") == 0);
    free(found);
}

TEST(even) {
    CHECK_STR_FREE("bb", longest_palindrome("cbbd"));
}

TEST(whole) {
    CHECK_STR_FREE("racecar", longest_palindrome("racecar"));
    CHECK_STR_FREE("a", longest_palindrome("a"));
}
