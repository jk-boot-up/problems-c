//// h
/* s consists of a, b and c. Returns the number of contiguous parts that contain all three letters. */
int number_of_substrings(const char *s);
//// v1
int number_of_substrings(const char *s) {
    int n = (int)strlen(s), count = 0;
    for (int i = 0; i < n; i++) {
        int seen = 0; /* one bit per letter */
        for (int j = i; j < n; j++) {
            seen |= 1 << (s[j] - 'a');
            if (seen < 7) continue;
            count += n - j;
            break;
        }
    }
    return count;
}
//// v2
int number_of_substrings(const char *s) {
    int last[] = {-1, -1, -1}, count = 0;
    for (int i = 0; s[i]; i++) {
        last[s[i] - 'a'] = i;
        count += 1 + imin(last[0], imin(last[1], last[2]));
    }
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(10, number_of_substrings("abcabc"));
    CHECK_INT(3, number_of_substrings("aaacb"));
    CHECK_INT(1, number_of_substrings("abc"));
    CHECK_INT(0, number_of_substrings("aabb"));
}
