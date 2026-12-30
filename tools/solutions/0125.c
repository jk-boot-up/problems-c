//// h
/* Returns whether s reads the same both ways, looking only at letters and digits and ignoring case. */
bool is_palindrome(const char *s);
//// v1
bool is_palindrome(const char *s) {
    int n = 0;
    char *clean = xmalloc(strlen(s) + 1), *reversed = xmalloc(strlen(s) + 1);
    for (; *s; s++) {
        if (isalnum((unsigned char)*s)) clean[n++] = (char)tolower((unsigned char)*s);
    }
    for (int i = 0; i < n; i++) reversed[i] = clean[n - 1 - i];
    bool same = memcmp(clean, reversed, (size_t)n) == 0;
    free(clean);
    free(reversed);
    return same;
}
//// v2
bool is_palindrome(const char *s) {
    int l = 0, r = (int)strlen(s) - 1;
    while (l < r) {
        while (l < r && !isalnum((unsigned char)s[l])) l++;
        while (l < r && !isalnum((unsigned char)s[r])) r--;
        if (tolower((unsigned char)s[l]) != tolower((unsigned char)s[r])) {
            return false;
        }
        l++;
        r--;
    }
    return true;
}
//// test
TEST(sentence_palindrome) {
    CHECK(is_palindrome("A man, a plan, a canal: Panama"));
}

TEST(not_palindrome) {
    CHECK(!is_palindrome("race a car"));
}

TEST(only_spaces) {
    CHECK(is_palindrome(" "));
}

TEST(digits_matter) {
    CHECK(!is_palindrome("0P"));
}
