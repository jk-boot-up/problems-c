//// h
/*
 * Replaces one letter so that the text is no palindrome any more and as small as possible. Returns "" if there is no way.
 * The caller frees the result.
 */
char *break_palindrome(const char *palindrome);
//// v1
static bool is_palindrome(const char *s) {
    for (int i = 0, j = (int)strlen(s) - 1; i < j; i++, j--) {
        if (s[i] != s[j]) return false;
    }
    return true;
}

char *break_palindrome(const char *palindrome) {
    char *best = copy_str(""), *text = copy_str(palindrome);
    for (int i = 0; text[i]; i++) {
        for (char c = 'a'; c <= 'b'; c++) {
            text[i] = c;
            if (is_palindrome(text) || (*best && strcmp(text, best) >= 0)) continue;
            free(best);
            best = copy_str(text);
        }
        text[i] = palindrome[i];
    }
    free(text);
    return best;
}
//// v2
char *break_palindrome(const char *palindrome) {
    int n = (int)strlen(palindrome), i = 0;
    if (n == 1) return copy_str("");
    char *text = copy_str(palindrome);
    while (i < n / 2 && text[i] == 'a') i++;
    if (i < n / 2) text[i] = 'a';
    else text[n - 1] = 'b'; /* only a's, except perhaps in the middle */
    return text;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("aaccba", break_palindrome("abccba"));
    CHECK_STR_FREE("", break_palindrome("a"));
    CHECK_STR_FREE("ab", break_palindrome("aa"));
    CHECK_STR_FREE("abb", break_palindrome("aba"));
}
