//// h
/* Returns whether goal results from moving letters from the front of s to its end. */
bool rotate_string(const char *s, const char *goal);
//// v1
bool rotate_string(const char *s, const char *goal) {
    size_t n = strlen(s);
    if (n != strlen(goal)) return false;
    for (size_t shift = 0; shift < n; shift++) {
        size_t i = 0;
        while (i < n && s[(shift + i) % n] == goal[i]) i++;
        if (i == n) return true;
    }
    return false;
}
//// v2
bool rotate_string(const char *s, const char *goal) {
    int n = (int)strlen(s);
    if (n != (int)strlen(goal)) return false;
    int *fail = xcalloc((size_t)n + 1, sizeof *fail); /* longest border of each beginning of goal */
    for (int i = 1, k = 0; i < n; i++) {
        while (k > 0 && goal[i] != goal[k]) k = fail[k - 1];
        if (goal[i] == goal[k]) k++;
        fail[i] = k;
    }
    bool found = false;
    for (int i = 0, k = 0; i < 2 * n && !found; i++) {
        while (k > 0 && s[i % n] != goal[k]) k = fail[k - 1];
        if (s[i % n] == goal[k]) k++;
        found = k == n;
    }
    free(fail);
    return found;
}
//// test
TEST(examples) {
    CHECK(rotate_string("abcde", "cdeab"));
    CHECK(!rotate_string("abcde", "abced"));
    CHECK(!rotate_string("aa", "a"));
    CHECK(rotate_string("aab", "aba"));
    CHECK(rotate_string("x", "x"));
}
