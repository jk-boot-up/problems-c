//// h
/* One turn prints any number of equal letters side by side, also over old ones. Returns the fewest turns to print s. */
int strange_printer(const char *s);
//// v1
/* Turns for the letters in front of end. */
static int turns(const char *s, const char *end) {
    if (s == end) return 0;
    int best = 1 + turns(s + 1, end);
    for (const char *k = s + 1; k < end; k++) {
        if (*k == *s) best = imin(best, turns(s, k) + turns(k + 1, end)); /* k is printed together with s */
    }
    return best;
}

int strange_printer(const char *s) {
    return turns(s, s + strlen(s));
}
//// v2
int strange_printer(const char *s) {
    int n = (int)strlen(s);
    int (*turns)[n + 1] = xcalloc((size_t)n + 1, sizeof *turns); /* turns[i][j]: for the letters i to j - 1 */
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j <= n; j++) {
            turns[i][j] = 1 + turns[i + 1][j];
            for (int k = i + 1; k < j; k++) {
                if (s[k] == s[i]) turns[i][j] = imin(turns[i][j], turns[i][k] + turns[k + 1][j]);
            }
        }
    }
    int result = turns[0][n];
    free(turns);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(2, strange_printer("aaabbb"));
    CHECK_INT(2, strange_printer("aba"));
    CHECK_INT(3, strange_printer("abcba"));
    CHECK_INT(1, strange_printer("zzzz"));
    CHECK_INT(5, strange_printer("abcabc"));
}
