//// h
/* Returns the number of contiguous parts of length 3 without a repeated letter. */
int count_good_substrings(const char *s);
//// v1
int count_good_substrings(const char *s) {
    const int size = 3;
    int count[26] = {0}, different = 0, good = 0;
    for (int i = 0; s[i]; i++) {
        if (count[s[i] - 'a']++ == 0) different++;
        if (i >= size && --count[s[i - size] - 'a'] == 0) different--;
        good += different == size;
    }
    return good;
}
//// v2
int count_good_substrings(const char *s) {
    int good = 0;
    for (; s[0] && s[1] && s[2]; s++) good += s[0] != s[1] && s[1] != s[2] && s[0] != s[2];
    return good;
}
//// test
TEST(examples) {
    CHECK_INT(1, count_good_substrings("xyzzaz"));
    CHECK_INT(4, count_good_substrings("aababcabc"));
    CHECK_INT(0, count_good_substrings("ab"));
}
