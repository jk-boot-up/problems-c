//// h
/*
 * In all n >= 3 words of equal length but one, the letters have the same distances from each to the next. Returns the other
 * word, which still belongs to the array.
 */
const char *odd_string(char *const *words, int n);
//// v1
const char *odd_string(char *const *words, int n) {
    StrMap count = {0}, last = {0}; /* by the differences: number of words and index of the last one */
    for (int i = 0; i < n; i++) {
        StrBuf differences = {0};
        for (const char *c = words[i]; c[1]; c++) {
            sb_int(&differences, c[1] - c[0]);
            sb_char(&differences, ',');
        }
        char *key = sb_take(&differences);
        ++*smap_at(&count, key);
        smap_put(&last, key, i);
        free(key);
    }
    const char *odd = NULL;
    for (MapEntry *e = NULL; (e = smap_next(&count, e));) {
        if (e->value == 1) odd = words[smap_get(&last, e->str, 0)];
    }
    smap_free(&count);
    smap_free(&last);
    return odd;
}
//// v2
static bool same(const char *a, const char *b) {
    int shift = a[0] - b[0];
    for (; *a; a++, b++) {
        if (*a - *b != shift) return false;
    }
    return true;
}

const char *odd_string(char *const *words, int n) {
    if (!same(words[0], words[1])) return same(words[0], words[2]) ? words[1] : words[0];
    int i = 2;
    while (i < n - 1 && same(words[0], words[i])) i++;
    return words[i];
}
//// sub
The map stores the last index and the count for each key. => One map stores the count for each key, another one the last index.
//// test
TEST(examples) {
    CHECK_STR("abc", odd_string(STRS("adc", "wzy", "abc")));
    CHECK_STR("bob", odd_string(STRS("aaa", "bob", "ccc", "ddd")));
    CHECK_STR("ba", odd_string(STRS("ba", "ab", "cd")));
}
