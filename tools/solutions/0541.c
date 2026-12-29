//// h
/* Reverses the first k of every 2 * k letters. The caller frees the result. */
char *reverse_str(const char *s, int k);
//// v1
char *reverse_str(const char *s, int k) {
    StrBuf out = {0};
    int n = (int)strlen(s);
    for (int from = 0, piece = 0; from < n; from += k, piece++) {
        int length = imin(k, n - from);
        if (piece % 2 == 1) {
            sb_mem(&out, s + from, length);
        } else {
            for (int i = length - 1; i >= 0; i--) sb_char(&out, s[from + i]);
        }
    }
    return sb_take(&out);
}
//// v2
char *reverse_str(const char *s, int k) {
    char *text = copy_str(s);
    int n = (int)strlen(s);
    for (int from = 0; from < n; from += 2 * k) {
        for (int i = from, j = imin(from + k, n) - 1; i < j; i++, j--) {
            char t = text[i];
            text[i] = text[j];
            text[j] = t;
        }
    }
    return text;
}
//// sub
the character array. => the changed copy of the string.
//// test
TEST(examples) {
    CHECK_STR_FREE("bacdfeg", reverse_str("abcdefg", 2));
    CHECK_STR_FREE("bacd", reverse_str("abcd", 2));
    CHECK_STR_FREE("cba", reverse_str("abc", 5));
    CHECK_STR_FREE("abc", reverse_str("abc", 1));
}
