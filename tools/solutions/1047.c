//// h
/* Deletes two equal neighbouring letters until there are none left. Returns what remains; the caller frees it. */
char *remove_duplicates(const char *s);
//// v1
char *remove_duplicates(const char *s) {
    char *text = copy_str(s);
    int n = (int)strlen(text), i = 1;
    while (i < n) {
        if (text[i] == text[i - 1]) {
            memmove(text + i - 1, text + i + 1, (size_t)(n - i)); /* with the '\0' at the end */
            n -= 2;
            i = 1;
        } else {
            i++;
        }
    }
    return text;
}
//// v2
char *remove_duplicates(const char *s) {
    StrBuf out = {0};
    for (; *s; s++) {
        if (out.len > 0 && out.data[out.len - 1] == *s) out.len--;
        else sb_char(&out, *s);
    }
    return sb_take(&out);
}
//// sub
O(n)** — the builder. => O(n)** — the buffer.
//// test
TEST(removes) {
    CHECK_STR_FREE("ca", remove_duplicates("abbaca"));
    CHECK_STR_FREE("ay", remove_duplicates("azxxzy"));
    CHECK_STR_FREE("", remove_duplicates("aa"));
    CHECK_STR_FREE("abc", remove_duplicates("abc"));
}
