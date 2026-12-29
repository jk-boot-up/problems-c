//// h
/* Returns whether t has exactly the letters of s in some order. */
bool is_anagram(const char *s, const char *t);
//// v1
static char *sorted(const char *s) {
    char *a = copy_str(s);
    qsort(a, strlen(a), 1, cmp_char);
    return a;
}

bool is_anagram(const char *s, const char *t) {
    char *a = sorted(s), *b = sorted(t);
    bool same = strcmp(a, b) == 0;
    free(a);
    free(b);
    return same;
}
//// v2
bool is_anagram(const char *s, const char *t) {
    int count[26] = {0};
    for (; *s; s++) count[*s - 'a']++;
    for (; *t; t++) count[*t - 'a']--;
    for (int c = 0; c < 26; c++) {
        if (count[c] != 0) return false;
    }
    return true;
}
//// test
TEST(checks) {
    CHECK(is_anagram("anagram", "nagaram"));
    CHECK(!is_anagram("rat", "car"));
    CHECK(!is_anagram("a", "ab"));
    CHECK(is_anagram("listen", "silent"));
}
