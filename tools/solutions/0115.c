//// h
/* Returns in how many ways t can be made by deleting characters of s. */
int num_distinct(const char *s, const char *t);
//// v1
int num_distinct(const char *s, const char *t) {
    if (*t == '\0') return 1;
    if (strlen(s) < strlen(t)) return 0;
    int ways = num_distinct(s + 1, t);
    if (*s == *t) ways += num_distinct(s + 1, t + 1);
    return ways;
}
//// v2
int num_distinct(const char *s, const char *t) {
    int n = (int)strlen(t);
    /* Unsigned: counts that do not matter for the answer may overflow, which is only allowed for unsigned types. */
    uint64_t *ways = xcalloc((size_t)n + 1, sizeof *ways);
    ways[0] = 1;
    for (; *s; s++) {
        for (int j = n; j >= 1; j--) {
            if (t[j - 1] == *s) ways[j] += ways[j - 1];
        }
    }
    int result = (int)ways[n];
    free(ways);
    return result;
}
//// test
TEST(counts) {
    CHECK_INT(3, num_distinct("rabbbit", "rabbit"));
    CHECK_INT(5, num_distinct("babgbag", "bag"));
    CHECK_INT(0, num_distinct("abc", "abcd"));
    CHECK_INT(3, num_distinct("aaa", "a"));
}
