//// h
/* t has the letters of s in another order and one more letter. Returns that letter. */
char find_the_difference(const char *s, const char *t);
//// v1
char find_the_difference(const char *s, const char *t) {
    size_t n = strlen(s), i = 0;
    char *a = copy_str(s), *b = copy_str(t);
    qsort(a, n, 1, cmp_char);
    qsort(b, n + 1, 1, cmp_char);
    while (i < n && a[i] == b[i]) i++;
    char added = b[i];
    free(a);
    free(b);
    return added;
}
//// v2
char find_the_difference(const char *s, const char *t) {
    int count[26] = {0};
    for (; *t; t++) count[*t - 'a']++;
    for (; *s; s++) count[*s - 'a']--;
    char c = 'a';
    while (count[c - 'a'] == 0) c++;
    return c;
}
//// v3
char find_the_difference(const char *s, const char *t) {
    char x = 0;
    for (; *s; s++) x ^= *s;
    for (; *t; t++) x ^= *t;
    return x;
}
//// test
TEST(examples) {
    CHECK_INT('e', find_the_difference("abcd", "abcde"));
    CHECK_INT('y', find_the_difference("", "y"));
    CHECK_INT('a', find_the_difference("a", "aa"));
}
