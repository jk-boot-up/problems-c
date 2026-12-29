//// h
/* Returns whether exactly k palindromes, none empty, can be formed from all letters of s. */
bool can_construct(const char *s, int k);
//// v1
bool can_construct(const char *s, int k) {
    int n = (int)strlen(s), odd = 0;
    char *letters = copy_str(s);
    qsort(letters, (size_t)n, 1, cmp_char);
    for (int i = 0, j = 0; i < n; i = j) {
        while (letters[j] == letters[i]) j++;
        odd += (j - i) % 2;
    }
    free(letters);
    return odd <= k && k <= n;
}
//// v2
bool can_construct(const char *s, int k) {
    int odd = 0, n = 0; /* odd: a bit for each letter with an odd count */
    for (; s[n]; n++) odd ^= 1 << (s[n] - 'a');
    return __builtin_popcount(odd) <= k && k <= n;
}
//// sub
At most `s.length()` are possible. => At most `n` are possible, one per letter.
//// test
TEST(examples) {
    CHECK(can_construct("annabelle", 2));
    CHECK(!can_construct("leetcode", 3));
    CHECK(can_construct("true", 4));
    CHECK(!can_construct("aa", 3));
}
