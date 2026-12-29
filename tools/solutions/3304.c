//// h
/*
 * The word is "a" at first; one step appends a copy in which each letter is replaced by the next one of the alphabet.
 * Returns the k-th letter (from 1 on) after enough steps.
 */
char kth_character(int k);
//// v1
char kth_character(int k) {
    StrBuf word = {0};
    sb_char(&word, 'a');
    while ((int)word.len < k) {
        for (int i = 0, n = (int)word.len; i < n; i++) {
            char c = word.data[i];
            sb_char(&word, c == 'z' ? 'a' : (char)(c + 1));
        }
    }
    char letter = word.data[k - 1];
    free(word.data);
    return letter;
}
//// v2
char kth_character(int k) { return (char)('a' + __builtin_popcount((unsigned)k - 1) % 26); }
//// test
TEST(examples) {
    CHECK_INT('b', kth_character(5));
    CHECK_INT('c', kth_character(10));
    CHECK_INT('a', kth_character(1));
    CHECK_INT('i', kth_character(256));
}
