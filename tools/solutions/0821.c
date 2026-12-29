//// h
/* Writes for each index of s the distance to the closest character c, which occurs at least once, to out. */
void shortest_to_char(const char *s, char c, int *out);
//// v1
void shortest_to_char(const char *s, char c, int *out) {
    int n = (int)strlen(s);
    for (int i = 0; i < n; i++) {
        int d = 0;
        while (!(i - d >= 0 && s[i - d] == c) && !(i + d < n && s[i + d] == c)) d++;
        out[i] = d;
    }
}
//// v2
void shortest_to_char(const char *s, char c, int *out) {
    int n = (int)strlen(s), last = -n;
    for (int i = 0; i < n; i++) {
        if (s[i] == c) last = i;
        out[i] = i - last;
    }
    last = 2 * n;
    for (int i = n - 1; i >= 0; i--) {
        if (s[i] == c) last = i;
        out[i] = imin(out[i], last - i);
    }
}
//// test
TEST(examples) {
    int out[12];
    shortest_to_char("loveleetcode", 'e', out);
    CHECK_ARR(out, 12, 3, 2, 1, 0, 1, 0, 0, 1, 2, 2, 1, 0);
    shortest_to_char("aaab", 'b', out);
    CHECK_ARR(out, 4, 3, 2, 1, 0);
    shortest_to_char("bca", 'b', out);
    CHECK_ARR(out, 3, 0, 1, 2);
}
