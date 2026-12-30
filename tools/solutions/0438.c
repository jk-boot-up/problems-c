//// h
/* Returns every index of s where a rearrangement of p begins (lowercase letters). The caller frees them. */
Vec find_anagrams(const char *s, const char *p);
//// v1
Vec find_anagrams(const char *s, const char *p) {
    Vec out = {0};
    int n = (int)strlen(s), k = (int)strlen(p);
    char *wanted = copy_str(p), *part = xmalloc((size_t)k);
    qsort(wanted, (size_t)k, 1, cmp_char);
    for (int i = 0; i + k <= n; i++) {
        memcpy(part, s + i, (size_t)k);
        qsort(part, (size_t)k, 1, cmp_char);
        if (memcmp(part, wanted, (size_t)k) == 0) vec_push(&out, i);
    }
    free(wanted);
    free(part);
    return out;
}
//// v2
/* Applies delta to need[c] and returns how the number of non-zero entries changed. */
static int change(int *need, int c, int delta) {
    int before = need[c] != 0;
    need[c] += delta;
    return (need[c] != 0) - before;
}

Vec find_anagrams(const char *s, const char *p) {
    Vec out = {0};
    int k = (int)strlen(p), need[26] = {0}, diff = 0;
    for (int i = 0; i < k; i++) need[p[i] - 'a']++;
    for (int c = 0; c < 26; c++) diff += need[c] != 0;
    for (int i = 0; s[i]; i++) {
        diff += change(need, s[i] - 'a', -1);
        if (i >= k) diff += change(need, s[i - k] - 'a', +1);
        if (i >= k - 1 && diff == 0) vec_push(&out, i - k + 1);
    }
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC("[0,6]", find_anagrams("cbaebabacd", "abc"));
    CHECK_VEC("[0,1,2]", find_anagrams("abab", "ab"));
    CHECK_VEC("[]", find_anagrams("a", "ab"));
}
