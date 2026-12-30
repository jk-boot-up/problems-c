//// h
/* Returns the number of substrings of the binary string in which the number of ones is at least the square of the zeros. */
int number_of_substrings(const char *s);
//// v1
int number_of_substrings(const char *s) {
    int total = 0;
    for (int i = 0; s[i]; i++) {
        long long zeros = 0, ones = 0;
        for (int j = i; s[j]; j++) {
            if (s[j] == '0') zeros++; else ones++;
            total += ones >= zeros * zeros;
        }
    }
    return total;
}
//// v2
int number_of_substrings(const char *s) {
    int n = (int)strlen(s), total = 0;
    int *before = xcalloc((size_t)n + 1, sizeof *before); /* places from 1 on: the last zero before each place, or 0 */
    for (int i = 1; i <= n; i++) before[i] = i == 1 || s[i - 2] == '0' ? i - 1 : before[i - 1];
    for (int end = 1; end <= n; end++) {
        int zeros = s[end - 1] == '0';
        for (int start = end; start > 0 && zeros * zeros <= n; start = before[start], zeros++) {
            int ones = end - before[start] - zeros;
            if (ones >= zeros * zeros) total += imin(start - before[start], ones - zeros * zeros + 1);
        }
    }
    free(before);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(5, number_of_substrings("00011"));
    CHECK_INT(16, number_of_substrings("101101"));
    CHECK_INT(0, number_of_substrings("0"));
    CHECK_INT(10, number_of_substrings("1111"));
}
