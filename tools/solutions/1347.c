//// h
/* s and t have the same length. Returns how many letters of t must be replaced to make it an anagram of s. */
int min_steps(const char *s, const char *t);
//// v1
int min_steps(const char *s, const char *t) {
    char *left = copy_str(t);
    for (; *s; s++) {
        char *at = strchr(left, *s);
        if (at) memmove(at, at + 1, strlen(at));
    }
    int steps = (int)strlen(left);
    free(left);
    return steps;
}
//// v2
int min_steps(const char *s, const char *t) {
    int diff[26] = {0}, steps = 0;
    for (; *s; s++, t++) {
        diff[*s - 'a']++;
        diff[*t - 'a']--;
    }
    for (int i = 0; i < 26; i++) steps += imax(0, diff[i]);
    return steps;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_steps("bab", "aba"));
    CHECK_INT(5, min_steps("leetcode", "practice"));
    CHECK_INT(0, min_steps("anagram", "mangaar"));
    CHECK_INT(2, min_steps("aa", "bb"));
}
