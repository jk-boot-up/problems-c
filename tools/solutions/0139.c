//// h
/* Returns whether s can be split into words of the dictionary, each usable many times. */
bool word_break(const char *s, char *const *word_dict, int n);
//// v1
bool word_break(const char *s, char *const *word_dict, int n) {
    int length = (int)strlen(s), head = 0, tail = 0;
    bool *seen = xcalloc((size_t)length + 1, sizeof *seen);
    int *queue = xmalloc((size_t)(length + 1) * sizeof *queue); /* positions where a word may start */
    queue[tail++] = 0;
    while (head < tail && !seen[length]) {
        int from = queue[head++];
        for (int i = 0; i < n; i++) {
            size_t len = strlen(word_dict[i]);
            if (strncmp(s + from, word_dict[i], len) != 0) continue;
            int to = from + (int)len;
            if (seen[to]) continue;
            seen[to] = true;
            queue[tail++] = to;
        }
    }
    bool reached = seen[length];
    free(seen);
    free(queue);
    return reached;
}
//// v2
bool word_break(const char *s, char *const *word_dict, int n) {
    StrMap words = {0};
    int length = (int)strlen(s), max_len = 0;
    for (int i = 0; i < n; i++) {
        smap_add(&words, word_dict[i]);
        max_len = imax(max_len, (int)strlen(word_dict[i]));
    }
    bool *ok = xcalloc((size_t)length + 1, sizeof *ok);
    ok[0] = true;
    for (int i = 1; i <= length; i++) {
        for (int j = i - 1; j >= imax(0, i - max_len) && !ok[i]; j--) {
            if (!ok[j]) continue;
            char *part = copy_mem(s + j, i - j);
            ok[i] = smap_has(&words, part);
            free(part);
        }
    }
    bool result = ok[length];
    free(ok);
    smap_free(&words);
    return result;
}
//// sub
`s.substring(j, i)` is in the dictionary => the part of `s` from `j` up to `i` is in the dictionary
//// test
TEST(examples) {
    CHECK(word_break("leetcode", STRS("leet", "code")));
    CHECK(word_break("applepenapple", STRS("apple", "pen")));
    CHECK(!word_break("catsandog", STRS("cats", "dog", "sand", "and", "cat")));
}

TEST(long_repeated) {
    char s[152];
    memset(s, 'a', 150);
    s[150] = 'b';
    s[151] = '\0';
    CHECK(!word_break(s, STRS("a", "aa", "aaa", "aaaa")));
}
