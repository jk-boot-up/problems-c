//// h
/* Returns the length of the longest run of one letter after changing at most k of the uppercase letters of s. */
int character_replacement(const char *s, int k);
//// v1
int character_replacement(const char *s, int k) {
    int best = 0;
    for (int start = 0; s[start]; start++) {
        int count[26] = {0}, most = 0;
        for (int end = start; s[end]; end++) {
            most = imax(most, ++count[s[end] - 'A']);
            int length = end - start + 1;
            if (length - most > k) break;
            best = imax(best, length);
        }
    }
    return best;
}
//// v2
int character_replacement(const char *s, int k) {
    int count[26] = {0}, left = 0, max_count = 0, best = 0;
    for (int right = 0; s[right]; right++) {
        max_count = imax(max_count, ++count[s[right] - 'A']);
        if (right - left + 1 - max_count > k) count[s[left++] - 'A']--;
        best = imax(best, right - left + 1);
    }
    return best;
}
//// test
TEST(lengths) {
    CHECK_INT(4, character_replacement("ABAB", 2));
    CHECK_INT(4, character_replacement("AABABBA", 1));
    CHECK_INT(1, character_replacement("A", 0));
    CHECK_INT(2, character_replacement("ABCDE", 1));
}
