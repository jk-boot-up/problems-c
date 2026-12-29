//// h
/* Returns the length of the longest substring of s, which is not empty, with only one letter. */
int max_power(const char *s);
//// v1
int max_power(const char *s) {
    int best = 0;
    for (int i = 0; s[i]; i++) {
        int j = i;
        while (s[j] == s[i]) j++;
        best = imax(best, j - i);
    }
    return best;
}
//// v2
int max_power(const char *s) {
    int best = 1, run = 1;
    for (int i = 1; s[i]; i++) {
        run = s[i] == s[i - 1] ? run + 1 : 1;
        best = imax(best, run);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, max_power("leetcode"));
    CHECK_INT(5, max_power("abbcccddddeeeeedcba"));
    CHECK_INT(1, max_power("j"));
}
