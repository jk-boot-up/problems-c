//// h
/* Returns whether s is a palindrome after deleting at most one letter. */
bool valid_palindrome(const char *s);
//// v1
static bool is_palindrome(const char *text, int n) {
    for (int l = 0, r = n - 1; l < r; l++, r--) {
        if (text[l] != text[r]) return false;
    }
    return true;
}

bool valid_palindrome(const char *s) {
    int n = (int)strlen(s);
    if (is_palindrome(s, n)) return true;
    char *shorter = xmalloc((size_t)n);
    bool found = false;
    for (int i = 0; i < n && !found; i++) { /* leave out the letter at i */
        memcpy(shorter, s, (size_t)i);
        memcpy(shorter + i, s + i + 1, (size_t)(n - 1 - i));
        found = is_palindrome(shorter, n - 1);
    }
    free(shorter);
    return found;
}
//// v2
static bool is_palindrome(const char *s, int l, int r) {
    while (l < r) {
        if (s[l++] != s[r--]) return false;
    }
    return true;
}

bool valid_palindrome(const char *s) {
    for (int l = 0, r = (int)strlen(s) - 1; l < r; l++, r--) {
        if (s[l] != s[r]) return is_palindrome(s, l + 1, r) || is_palindrome(s, l, r - 1);
    }
    return true;
}
//// test
TEST(checks) {
    CHECK(valid_palindrome("aba"));
    CHECK(valid_palindrome("abca"));
    CHECK(!valid_palindrome("abc"));
    CHECK(valid_palindrome("deeee"));
    CHECK(valid_palindrome("cbbcc"));
}
