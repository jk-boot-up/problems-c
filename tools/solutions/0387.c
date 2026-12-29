//// h
/* Returns the index of the first letter of s that occurs only once, or -1. */
int first_uniq_char(const char *s);
//// v1
int first_uniq_char(const char *s) {
    for (int i = 0; s[i]; i++) {
        if (strchr(s, s[i]) == strrchr(s, s[i])) return i;
    }
    return -1;
}
//// v2
int first_uniq_char(const char *s) {
    int count[26] = {0};
    for (int i = 0; s[i]; i++) count[s[i] - 'a']++;
    for (int i = 0; s[i]; i++) {
        if (count[s[i] - 'a'] == 1) return i;
    }
    return -1;
}
//// test
TEST(finds) {
    CHECK_INT(0, first_uniq_char("leetcode"));
    CHECK_INT(2, first_uniq_char("loveleetcode"));
    CHECK_INT(-1, first_uniq_char("aabb"));
}
