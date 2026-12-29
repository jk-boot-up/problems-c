//// h
/*
 * Returns the number of substrings (counted by position) that consist of some zeros and then as many ones, or the other way
 * round.
 */
int count_binary_substrings(const char *s);
//// v1
int count_binary_substrings(const char *s) {
    int total = 0;
    for (int i = 1; s[0] && s[i]; i++) {
        char left = s[i - 1], right = s[i];
        if (left == right) continue;
        for (int a = i - 1, b = i; a >= 0 && s[a] == left && s[b] == right; a--, b++) total++;
    }
    return total;
}
//// v2
int count_binary_substrings(const char *s) {
    int previous = 0, current = 1, total = 0; /* lengths of the last two runs */
    for (int i = 1; s[i]; i++) {
        if (s[i] == s[i - 1]) {
            current++;
            continue;
        }
        total += imin(previous, current);
        previous = current;
        current = 1;
    }
    return total + imin(previous, current);
}
//// test
TEST(examples) {
    CHECK_INT(6, count_binary_substrings("00110011"));
    CHECK_INT(4, count_binary_substrings("10101"));
    CHECK_INT(0, count_binary_substrings("000"));
    CHECK_INT(3, count_binary_substrings("00011111"));
}
