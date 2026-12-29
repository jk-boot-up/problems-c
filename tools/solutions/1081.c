//// h
/* Returns the smallest subsequence of s (letters a to z) with each occurring letter exactly once. The caller frees it. */
char *smallest_subsequence(const char *s);
//// v1
/* taken holds the size letters chosen so far; best the smallest complete choice. */
static void choose(const char *s, char *taken, int size, int need, char *best) {
    if (size == need) {
        taken[size] = '\0';
        if (strcmp(taken, best) < 0) strcpy(best, taken);
        return;
    }
    if (!*s) return;
    if (!memchr(taken, *s, (size_t)size)) {
        taken[size] = *s;
        choose(s + 1, taken, size + 1, need, best);
    }
    choose(s + 1, taken, size, need, best);
}

char *smallest_subsequence(const char *s) {
    char taken[27] = "", best[27] = "~"; /* '~' is larger than all letters */
    int need = 0;
    for (char c = 'a'; c <= 'z'; c++) need += strchr(s, c) != NULL;
    choose(s, taken, 0, need, best);
    return copy_str(best);
}
//// v2
char *smallest_subsequence(const char *s) {
    int ahead[26] = {0}, size = 0;
    char stack[27];
    bool used[26] = {false};
    for (const char *c = s; *c; c++) ahead[*c - 'a']++;
    for (; *s; s++) {
        ahead[*s - 'a']--;
        if (used[*s - 'a']) continue;
        while (size > 0 && stack[size - 1] > *s && ahead[stack[size - 1] - 'a'] > 0) used[stack[--size] - 'a'] = false;
        stack[size++] = *s;
        used[*s - 'a'] = true;
    }
    return copy_mem(stack, size);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("abc", smallest_subsequence("bcabc"));
    CHECK_STR_FREE("acdb", smallest_subsequence("cbacdcbc"));
    CHECK_STR_FREE("letcod", smallest_subsequence("leetcode"));
    CHECK_STR_FREE("z", smallest_subsequence("zzz"));
}
