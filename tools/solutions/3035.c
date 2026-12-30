//// h
/* Any two letters of the n words may be swapped, any number of times. Returns the largest possible number of palindromes. */
int max_palindromes_after_operations(char *const *words, int n);
//// v1
int max_palindromes_after_operations(char *const *words, int n) {
    int count[26] = {0}, pairs = 0;
    for (int i = 0; i < n; i++) {
        for (const char *c = words[i]; *c; c++) count[*c - 'a']++;
    }
    for (int i = 0; i < 26; i++) pairs += count[i] / 2;
    int *most = xcalloc((size_t)pairs + 1, sizeof *most); /* most[p]: palindromes with p pairs of equal letters */
    for (int i = 0; i < n; i++) {
        int need = (int)strlen(words[i]) / 2;
        for (int p = pairs; p >= need; p--) most[p] = imax(most[p], most[p - need] + 1);
    }
    int result = most[pairs];
    free(most);
    return result;
}
//// v2
int max_palindromes_after_operations(char *const *words, int n) {
    int count[26] = {0}, pairs = 0, made = 0, *need = xmalloc((size_t)n * sizeof *need);
    for (int i = 0; i < n; i++) {
        need[i] = (int)strlen(words[i]) / 2;
        for (const char *c = words[i]; *c; c++) count[*c - 'a']++;
    }
    for (int i = 0; i < 26; i++) pairs += count[i] / 2;
    sort_ints(need, n);
    while (made < n && need[made] <= pairs) pairs -= need[made++];
    free(need);
    return made;
}
//// test
TEST(examples) {
    CHECK_INT(3, max_palindromes_after_operations(STRS("abbb", "ba", "aa")));
    CHECK_INT(2, max_palindromes_after_operations(STRS("abc", "ab")));
    CHECK_INT(1, max_palindromes_after_operations(STRS("cd", "ef", "a")));
    CHECK_INT(0, max_palindromes_after_operations(STRS("ab")));
}
