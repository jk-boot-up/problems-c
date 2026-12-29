//// h
/*
 * Removes letters (small ones) until each occurs only once, so that the result comes first in the alphabet. The caller frees
 * the result.
 */
char *remove_duplicate_letters(const char *s);
//// v1
char *remove_duplicate_letters(const char *s) {
    char *text = copy_str(s);
    StrBuf out = {0};
    while (*text) {
        int left[26] = {0}, best = 0;
        for (const char *c = text; *c; c++) left[*c - 'a']++;
        for (int i = 0; text[i]; i++) {
            if (text[i] < text[best]) best = i;
            if (--left[text[i] - 'a'] == 0) break;
        }
        char letter = text[best], *end = text;
        sb_char(&out, letter);
        for (const char *c = text + best + 1; *c; c++) {
            if (*c != letter) *end++ = *c;
        }
        *end = '\0';
    }
    free(text);
    return sb_take(&out);
}
//// v2
char *remove_duplicate_letters(const char *s) {
    int last[26] = {0}, size = 0;
    bool used[26] = {false};
    char out[27];
    for (int i = 0; s[i]; i++) last[s[i] - 'a'] = i;
    for (int i = 0; s[i]; i++) {
        if (used[s[i] - 'a']) continue;
        while (size > 0 && out[size - 1] > s[i] && last[out[size - 1] - 'a'] > i) used[out[--size] - 'a'] = false;
        out[size++] = s[i];
        used[s[i] - 'a'] = true;
    }
    return copy_mem(out, size);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("abc", remove_duplicate_letters("bcabc"));
    CHECK_STR_FREE("acdb", remove_duplicate_letters("cbacdcbc"));
    CHECK_STR_FREE("a", remove_duplicate_letters("aaa"));
    CHECK_STR_FREE("bac", remove_duplicate_letters("bbcaac"));
}
