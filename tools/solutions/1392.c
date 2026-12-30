//// h
/* Returns the longest prefix of s, except s itself, that is also a suffix; it can be empty. The caller frees it. */
char *longest_prefix(const char *s);
//// v1
char *longest_prefix(const char *s) {
    size_t n = strlen(s), length = n - 1;
    while (length > 0 && memcmp(s, s + n - length, length) != 0) length--;
    return copy_mem(s, (int)length);
}
//// v2
char *longest_prefix(const char *s) {
    const long long mod = 1000000007, base = 131;
    long long prefix = 0, suffix = 0, power = 1;
    size_t n = strlen(s), best = 0;
    for (size_t length = 1; length < n; length++) {
        prefix = (prefix * base + s[length - 1]) % mod;
        suffix = (suffix + s[n - length] * power) % mod;
        power = power * base % mod;
        if (prefix == suffix && memcmp(s, s + n - length, length) == 0) best = length;
    }
    return copy_mem(s, (int)best);
}
//// v3
char *longest_prefix(const char *s) {
    int n = (int)strlen(s), *border = xcalloc((size_t)n, sizeof *border);
    for (int i = 1, length = 0; i < n; i++) {
        while (length > 0 && s[i] != s[length]) length = border[length - 1];
        if (s[i] == s[length]) length++;
        border[i] = length;
    }
    char *result = copy_mem(s, border[n - 1]);
    free(border);
    return result;
}
//// sub
`regionMatches` compares both parts => `memcmp` compares both parts
//// test
TEST(examples) {
    CHECK_STR_FREE("l", longest_prefix("level"));
    CHECK_STR_FREE("abab", longest_prefix("ababab"));
    CHECK_STR_FREE("", longest_prefix("a"));
    CHECK_STR_FREE("aabaa", longest_prefix("aabaabaa"));
}
