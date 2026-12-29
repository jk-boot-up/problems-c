//// h
/* Every star removes itself and the closest letter on its left. Returns what remains; the caller frees it. */
char *remove_stars(const char *s);
//// v1
char *remove_stars(const char *s) {
    StrBuf out = {0};
    for (; *s; s++) {
        if (*s == '*') out.len--;
        else sb_char(&out, *s);
    }
    return sb_take(&out);
}
//// v2
char *remove_stars(const char *s) {
    StrBuf out = {0};
    int stars = 0; /* stars that still have to remove a letter */
    for (int i = (int)strlen(s) - 1; i >= 0; i--) {
        if (s[i] == '*') stars++;
        else if (stars > 0) stars--;
        else sb_char(&out, s[i]);
    }
    for (int l = 0, r = out.len - 1; l < r; l++, r--) {
        char t = out.data[l];
        out.data[l] = out.data[r];
        out.data[r] = t;
    }
    return sb_take(&out);
}
//// sub
O(n)** — the builder. => O(n)** — the buffer.
//// test
TEST(removes) {
    CHECK_STR_FREE("lecoe", remove_stars("leet**cod*e"));
    CHECK_STR_FREE("", remove_stars("erase*****"));
    CHECK_STR_FREE("abc", remove_stars("abc"));
}
