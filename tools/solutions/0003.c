//// h
/* Returns the length of the longest substring of the ASCII string s without a repeated character. */
int length_of_longest_substring(const char *s);
//// v1
int length_of_longest_substring(const char *s) {
    HashMap window = {0}; /* used as a set */
    int left = 0, best = 0;
    for (int right = 0; s[right]; right++) {
        while (map_has(&window, s[right])) {
            map_remove(&window, s[left++]);
        }
        map_add(&window, s[right]);
        best = imax(best, right - left + 1);
    }
    map_free(&window);
    return best;
}
//// v2
int length_of_longest_substring(const char *s) {
    int last[128];
    for (int c = 0; c < 128; c++) last[c] = -1;
    int left = 0, best = 0;
    for (int right = 0; s[right]; right++) {
        int c = s[right];
        if (last[c] >= left) {
            left = last[c] + 1;
        }
        last[c] = right;
        best = imax(best, right - left + 1);
    }
    return best;
}
//// test
TEST(finds) {
    CHECK_INT(3, length_of_longest_substring("abcabcbb"));
    CHECK_INT(1, length_of_longest_substring("bbbbb"));
    CHECK_INT(3, length_of_longest_substring("pwwkew"));
    CHECK_INT(2, length_of_longest_substring("abba"));
    CHECK_INT(3, length_of_longest_substring("dvdf"));
}

TEST(empty) {
    CHECK_INT(0, length_of_longest_substring(""));
}
