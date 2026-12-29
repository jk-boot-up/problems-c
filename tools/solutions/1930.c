//// h
/* Returns the number of different palindromes of length 3 that are subsequences of s, which consists of small letters. */
int count_palindromic_subsequence(const char *s);
//// v1
int count_palindromic_subsequence(const char *s) {
    int total = 0;
    for (char c = 'a'; c <= 'z'; c++) {
        const char *first = strchr(s, c), *last = strrchr(s, c);
        int middle = 0; /* the letters in between, one bit each */
        if (!first) continue;
        for (const char *p = first + 1; p < last; p++) middle |= 1 << (*p - 'a');
        total += __builtin_popcount(middle);
    }
    return total;
}
//// v2
int count_palindromic_subsequence(const char *s) {
    int count[26] = {0}, outer[26] = {0}, total = 0; /* count: how often each letter is still to come */
    unsigned left = 0, right = 0;
    for (const char *c = s; *c; c++) {
        count[*c - 'a']++;
        right |= 1u << (*c - 'a');
    }
    for (; *s; s++) {
        int i = *s - 'a';
        if (--count[i] == 0) right &= ~(1u << i);
        outer[i] |= left & right;
        left |= 1u << i;
    }
    for (int i = 0; i < 26; i++) total += __builtin_popcount(outer[i]);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(3, count_palindromic_subsequence("aabca"));
    CHECK_INT(0, count_palindromic_subsequence("adc"));
    CHECK_INT(4, count_palindromic_subsequence("bbcbaba"));
    CHECK_INT(1, count_palindromic_subsequence("aaaa"));
}
