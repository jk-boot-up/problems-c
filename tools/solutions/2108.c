//// h
/* Returns the first of the n words that reads the same in both directions, or "". It still belongs to words. */
const char *first_palindrome(char *const *words, int n);
//// v1
const char *first_palindrome(char *const *words, int n) {
    for (int i = 0; i < n; i++) {
        int length = (int)strlen(words[i]);
        char *reversed = copy_str(words[i]);
        for (int k = 0; k < length; k++) reversed[k] = words[i][length - 1 - k];
        bool same = strcmp(reversed, words[i]) == 0;
        free(reversed);
        if (same) return words[i];
    }
    return "";
}
//// v2
static bool is_palindrome(const char *w) {
    for (int i = 0, j = (int)strlen(w) - 1; i < j; i++, j--) {
        if (w[i] != w[j]) return false;
    }
    return true;
}

const char *first_palindrome(char *const *words, int n) {
    for (int i = 0; i < n; i++) {
        if (is_palindrome(words[i])) return words[i];
    }
    return "";
}
//// sub
**Library functions.** This is short, but always reverses => **Reversed copy.** This is simple, but always reverses
//// test
TEST(examples) {
    CHECK_STR("ada", first_palindrome(STRS("abc", "car", "ada", "racecar", "cool")));
    CHECK_STR("racecar", first_palindrome(STRS("notapalindrome", "racecar")));
    CHECK_STR("", first_palindrome(STRS("def", "ghi")));
    CHECK_STR("a", first_palindrome(STRS("ab", "a")));
}
