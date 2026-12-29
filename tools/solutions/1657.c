//// h
/* Returns whether word1 becomes word2 by reordering letters and by exchanging two letters everywhere, any number of times. */
bool close_strings(const char *word1, const char *word2);
//// v1
bool close_strings(const char *word1, const char *word2) {
    int a[26] = {0}, b[26] = {0};
    for (; *word1; word1++) a[*word1 - 'a']++;
    for (; *word2; word2++) b[*word2 - 'a']++;
    for (int i = 0; i < 26; i++) {
        if ((a[i] == 0) != (b[i] == 0)) return false;
    }
    for (int i = 0; i < 26; i++) { /* find a partner for each count */
        int j = 0;
        while (j < 26 && b[j] != a[i]) j++;
        if (j == 26) return false;
        b[j] = -1;
    }
    return true;
}
//// v2
bool close_strings(const char *word1, const char *word2) {
    if (strlen(word1) != strlen(word2)) return false;
    int a[26] = {0}, b[26] = {0};
    for (; *word1; word1++) a[*word1 - 'a']++;
    for (; *word2; word2++) b[*word2 - 'a']++;
    for (int i = 0; i < 26; i++) {
        if ((a[i] == 0) != (b[i] == 0)) return false;
    }
    sort_ints(a, 26);
    sort_ints(b, 26);
    return memcmp(a, b, sizeof a) == 0;
}
//// test
TEST(checks) {
    CHECK(close_strings("abc", "bca"));
    CHECK(!close_strings("a", "aa"));
    CHECK(close_strings("cabbba", "abbccc"));
    CHECK(!close_strings("uau", "ssx"));
}
