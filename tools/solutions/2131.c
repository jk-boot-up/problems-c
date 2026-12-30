//// h
/* Each of the n words has two letters. Returns the length of the longest palindrome that can be put together from some. */
int longest_palindrome(char *const *words, int n);
//// v1
int longest_palindrome(char *const *words, int n) {
    bool *used = xcalloc((size_t)n, sizeof *used);
    int length = 0, middle = 0;
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        const char *w = words[i];
        for (int j = i + 1; j < n && !used[i]; j++) {
            if (used[j] || w[0] != words[j][1] || w[1] != words[j][0]) continue;
            used[i] = used[j] = true;
            length += 4;
        }
        if (!used[i] && w[0] == w[1]) middle = 2;
    }
    free(used);
    return length + middle;
}
//// v2
int longest_palindrome(char *const *words, int n) {
    int waiting[26][26] = {{0}}, length = 0, twins = 0; /* twins: waiting words with two equal letters */
    for (int i = 0; i < n; i++) {
        int a = words[i][0] - 'a', b = words[i][1] - 'a';
        if (waiting[b][a] > 0) {
            waiting[b][a]--;
            length += 4;
            twins -= a == b;
        } else {
            waiting[a][b]++;
            twins += a == b;
        }
    }
    return length + (twins > 0 ? 2 : 0);
}
//// test
TEST(examples) {
    CHECK_INT(6, longest_palindrome(STRS("lc", "cl", "gg")));
    CHECK_INT(8, longest_palindrome(STRS("ab", "ty", "yt", "lc", "cl", "ab")));
    CHECK_INT(2, longest_palindrome(STRS("cc", "ll", "xx")));
    CHECK_INT(6, longest_palindrome(STRS("aa", "aa", "aa")));
    CHECK_INT(0, longest_palindrome(STRS("ab", "ab")));
}
