//// h
/* The words of s are separated by single spaces. Returns a text with the letters of each word reversed; the caller frees it. */
char *reverse_words(const char *s);
//// v1
char *reverse_words(const char *s) {
    char *copy = copy_str(s); /* strtok writes into the text */
    StrBuf out = {0};
    for (const char *word = strtok(copy, " "); word; word = strtok(NULL, " ")) {
        if (out.len > 0) sb_char(&out, ' ');
        for (size_t i = strlen(word); i > 0; i--) sb_char(&out, word[i - 1]);
    }
    free(copy);
    return sb_take(&out);
}
//// v2
char *reverse_words(const char *s) {
    char *a = copy_str(s);
    int n = (int)strlen(a);
    for (int start = 0; start < n;) {
        int end = start;
        while (end < n && a[end] != ' ') end++;
        for (int l = start, r = end - 1; l < r; l++, r--) {
            char t = a[l];
            a[l] = a[r];
            a[r] = t;
        }
        start = end + 1;
    }
    return a;
}
//// sub
**Library functions.** `split` separates the words, `reverse` turns each one around. Many short texts are created on the way. => **Cut and append.** `strtok` separates the words. The letters of each one are appended to the result from the last to the first.
//// test
TEST(examples) {
    CHECK_STR_FREE("s'teL ekat edoCteeL tsetnoc", reverse_words("Let's take LeetCode contest"));
    CHECK_STR_FREE("rM gniD", reverse_words("Mr Ding"));
}
