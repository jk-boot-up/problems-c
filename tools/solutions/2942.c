//// h
/* Returns the indices of the words that contain the letter x. The caller frees the result. */
Vec find_words_containing(char *const *words, int n, char x);
//// v1
Vec find_words_containing(char *const *words, int n, char x) {
    Vec found = {0};
    for (int i = 0; i < n; i++) {
        int letters = 0;
        for (const char *c = words[i]; *c; c++) letters |= 1 << (*c - 'a');
        if (letters >> (x - 'a') & 1) vec_push(&found, i);
    }
    return found;
}
//// v2
Vec find_words_containing(char *const *words, int n, char x) {
    Vec found = {0};
    for (int i = 0; i < n; i++) {
        if (strchr(words[i], x)) vec_push(&found, i);
    }
    return found;
}
//// sub
**indexOf.** It returns the first position or -1, and stops at the first hit. => **strchr.** It returns a pointer to the first occurrence or `NULL`, and stops at the first hit.
//// test
TEST(examples) {
    CHECK_VEC("[0,1]", find_words_containing(STRS("leet", "code"), 'e'));
    CHECK_VEC("[0,2]", find_words_containing(STRS("abc", "bcd", "aaaa", "cbc"), 'a'));
    CHECK_VEC("[]", find_words_containing(STRS("abc", "bcd", "aaaa", "cbc"), 'z'));
}
