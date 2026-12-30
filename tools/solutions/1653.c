//// h
/* s consists of a and b. Returns the fewest letters to delete until no b stands in front of an a. */
int minimum_deletions(const char *s);
//// v1
int minimum_deletions(const char *s) {
    int n = (int)strlen(s), best = n;
    for (int k = 0; k <= n; k++) { /* the first k letters become a, the others b */
        int wrong = 0;
        for (int i = 0; i < n; i++) wrong += s[i] == (i < k ? 'b' : 'a');
        best = imin(best, wrong);
    }
    return best;
}
//// v2
int minimum_deletions(const char *s) {
    int n = (int)strlen(s), before = 0, *after = xcalloc((size_t)n + 1, sizeof *after); /* after[i]: a's from i on */
    for (int i = n - 1; i >= 0; i--) after[i] = after[i + 1] + (s[i] == 'a');
    int best = after[0];
    for (int k = 1; k <= n; k++) {
        before += s[k - 1] == 'b';
        best = imin(best, before + after[k]);
    }
    free(after);
    return best;
}
//// v3
int minimum_deletions(const char *s) {
    int deletions = 0, b = 0;
    for (; *s; s++) {
        if (*s == 'b') b++;
        else deletions = imin(deletions + 1, b);
    }
    return deletions;
}
//// test
TEST(examples) {
    CHECK_INT(2, minimum_deletions("aababbab"));
    CHECK_INT(2, minimum_deletions("bbaaaaabb"));
    CHECK_INT(0, minimum_deletions("aabb"));
    CHECK_INT(1, minimum_deletions("ba"));
}
