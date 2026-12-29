//// h
/* order lists the 26 small letters in the order of another alphabet. Returns whether the n words are sorted by it. */
bool is_alien_sorted(char *const *words, int n, const char *order);
//// v1
/* Replaces each letter by the normal letter with the same rank. The caller frees the result. */
static char *translate(const char *word, const char *order) {
    char *result = copy_str(word);
    for (char *c = result; *c; c++) *c = (char)('a' + (strchr(order, *c) - order));
    return result;
}

bool is_alien_sorted(char *const *words, int n, const char *order) {
    char *last = copy_str("");
    bool sorted = true;
    for (int i = 0; i < n && sorted; i++) {
        char *now = translate(words[i], order);
        sorted = strcmp(last, now) <= 0;
        free(last);
        last = now;
    }
    free(last);
    return sorted;
}
//// v2
bool is_alien_sorted(char *const *words, int n, const char *order) {
    int rank[26];
    for (int i = 0; i < 26; i++) rank[order[i] - 'a'] = i;
    for (int w = 1; w < n; w++) {
        const char *a = words[w - 1], *b = words[w];
        while (*a && *a == *b) a++, b++;
        if (!*a) continue;
        if (!*b || rank[*a - 'a'] > rank[*b - 'a']) return false;
    }
    return true;
}
//// sub
`compareTo` gives => `strcmp` gives
//// test
TEST(examples) {
    CHECK(is_alien_sorted(STRS("hello", "leetcode"), "hlabcdefgijkmnopqrstuvwxyz"));
    CHECK(!is_alien_sorted(STRS("word", "world", "row"), "worldabcefghijkmnpqstuvxyz"));
    CHECK(!is_alien_sorted(STRS("apple", "app"), "abcdefghijklmnopqrstuvwxyz"));
    CHECK(is_alien_sorted(STRS("app", "apple"), "abcdefghijklmnopqrstuvwxyz"));
}
