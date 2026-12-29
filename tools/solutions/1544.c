//// h
/*
 * Removes neighbours that are the same letter, once small and once capital, until there are none left. Returns what remains;
 * the caller frees it.
 */
char *make_good(const char *s);
//// v1
char *make_good(const char *s) {
    char *text = copy_str(s);
    int n = (int)strlen(text), i = 1;
    while (i < n) {
        if (abs(text[i] - text[i - 1]) == 'a' - 'A') {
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
char *make_good(const char *s) {
    StrBuf stack = {0};
    for (; *s; s++) {
        if (stack.len > 0 && abs(stack.data[stack.len - 1] - *s) == 'a' - 'A') stack.len--;
        else sb_char(&stack, *s);
    }
    return sb_take(&stack);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("leetcode", make_good("leEeetcode"));
    CHECK_STR_FREE("", make_good("abBAcC"));
    CHECK_STR_FREE("s", make_good("s"));
    CHECK_STR_FREE("aa", make_good("aa"));
    CHECK_STR_FREE("", make_good("PpXxPxXp"));
}
