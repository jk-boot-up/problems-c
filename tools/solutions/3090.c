//// h
/* Returns the length of the longest contiguous part of s that contains no letter more than twice. */
int maximum_length_substring(const char *s);
//// v1
int maximum_length_substring(const char *s) {
    int best = 0;
    for (; *s; s++) {
        int count[26] = {0}, length = 0;
        while (s[length] && ++count[s[length] - 'a'] <= 2) length++;
        best = imax(best, length);
    }
    return best;
}
//// v2
int maximum_length_substring(const char *s) {
    int count[26] = {0}, best = 0;
    for (int from = 0, to = 0; s[to]; to++) {
        int c = s[to] - 'a';
        count[c]++;
        while (count[c] > 2) count[s[from++] - 'a']--;
        best = imax(best, to - from + 1);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(4, maximum_length_substring("bcbbbcba"));
    CHECK_INT(2, maximum_length_substring("aaaa"));
    CHECK_INT(6, maximum_length_substring("abcabc"));
}
