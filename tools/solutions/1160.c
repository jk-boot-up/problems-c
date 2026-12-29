//// h
/* Returns the total length of those of the n words that can be built from chars, using each of its letters at most once. */
int count_characters(char *const *words, int n, const char *chars);
//// v1
int count_characters(char *const *words, int n, const char *chars) {
    char *left = copy_str(chars);
    int total = 0;
    for (int i = 0; i < n; i++) {
        const char *letter = words[i];
        strcpy(left, chars);
        for (char *at; *letter && (at = strchr(left, *letter)); letter++) memmove(at, at + 1, strlen(at));
        if (!*letter) total += (int)strlen(words[i]);
    }
    free(left);
    return total;
}
//// v2
int count_characters(char *const *words, int n, const char *chars) {
    int supply[26] = {0}, total = 0;
    for (; *chars; chars++) supply[*chars - 'a']++;
    for (int i = 0; i < n; i++) {
        int used[26] = {0};
        bool good = true;
        for (const char *c = words[i]; *c; c++) good &= ++used[*c - 'a'] <= supply[*c - 'a'];
        if (good) total += (int)strlen(words[i]);
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(6, count_characters(STRS("cat", "bt", "hat", "tree"), "atach"));
    CHECK_INT(10, count_characters(STRS("hello", "world", "leetcode"), "welldonehoneyr"));
    CHECK_INT(0, count_characters(STRS("aa"), "a"));
}
