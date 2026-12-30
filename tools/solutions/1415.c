//// h
/*
 * A happy string consists of a, b and c, with no equal neighbours. Returns the k-th one of length n in alphabetical order,
 * or "" if there are fewer. The caller frees the result.
 */
char *get_happy_string(int n, int k);
//// v1
/* Completes the text, which has length letters; left counts down to the wanted string. */
static bool build(char *out, int length, int n, int *left) {
    if (length == n) return --*left == 0;
    for (char c = 'a'; c <= 'c'; c++) {
        if (length > 0 && out[length - 1] == c) continue;
        out[length] = c;
        if (build(out, length + 1, n, left)) return true;
    }
    return false;
}

char *get_happy_string(int n, int k) {
    char *out = xcalloc((size_t)n + 1, 1);
    if (!build(out, 0, n, &k)) out[0] = '\0';
    return out;
}
//// v2
char *get_happy_string(int n, int k) {
    char *out = xcalloc((size_t)n + 1, 1);
    int block = 1 << (n - 1); /* number of strings with the same letters so far */
    k--;
    if (k >= 3 * block) return out;
    out[0] = (char)('a' + k / block);
    for (int i = 1; i < n; i++) {
        k %= block;
        block /= 2;
        char smaller = out[i - 1] == 'a' ? 'b' : 'a', larger = out[i - 1] == 'c' ? 'b' : 'c';
        out[i] = k < block ? smaller : larger;
    }
    return out;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("c", get_happy_string(1, 3));
    CHECK_STR_FREE("", get_happy_string(1, 4));
    CHECK_STR_FREE("cab", get_happy_string(3, 9));
    CHECK_STR_FREE("abab", get_happy_string(4, 1));
}
