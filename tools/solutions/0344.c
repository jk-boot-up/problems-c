//// h
/* Reverses the n characters of s in place. */
void reverse_string(char *s, int n);
//// v1
void reverse_string(char *s, int n) {
    char *copy = copy_mem(s, n);
    for (int i = 0; i < n; i++) s[i] = copy[n - 1 - i];
    free(copy);
}
//// v2
void reverse_string(char *s, int n) {
    for (int l = 0, r = n - 1; l < r; l++, r--) {
        char t = s[l];
        s[l] = s[r];
        s[r] = t;
    }
}
//// test
TEST(hello) {
    char s[] = "hello";
    reverse_string(s, 5);
    CHECK_STR("olleh", s);
}

TEST(even) {
    char s[] = "Hannah";
    reverse_string(s, 6);
    CHECK_STR("hannaH", s);
}
