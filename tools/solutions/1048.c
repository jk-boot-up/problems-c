//// h
/*
 * In a chain, each word comes from the one before by inserting one letter at any place. Returns the largest number of words
 * in a chain.
 */
int longest_str_chain(char *const *words, int n);
//// v1
static int cmp_length(const void *a, const void *b) {
    size_t x = strlen(*(char *const *)a), y = strlen(*(char *const *)b);
    return (x > y) - (x < y);
}

/* Returns whether b is a with one more letter. */
static bool precedes(const char *a, const char *b) {
    if (strlen(a) + 1 != strlen(b)) return false;
    for (; *a && *b; b++) a += *a == *b;
    return !*a;
}

int longest_str_chain(char *const *words, int n) {
    char **w = xmalloc((size_t)n * sizeof *w);
    int *dp = xcalloc((size_t)n, sizeof *dp), best = 0;
    memcpy(w, words, (size_t)n * sizeof *w);
    qsort(w, (size_t)n, sizeof *w, cmp_length);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] > dp[i] && precedes(w[j], w[i])) dp[i] = dp[j];
        }
        best = imax(best, ++dp[i]);
    }
    free(w);
    free(dp);
    return best;
}
//// v2
static int cmp_length(const void *a, const void *b) {
    size_t x = strlen(*(char *const *)a), y = strlen(*(char *const *)b);
    return (x > y) - (x < y);
}

int longest_str_chain(char *const *words, int n) {
    char **w = xmalloc((size_t)n * sizeof *w);
    memcpy(w, words, (size_t)n * sizeof *w);
    qsort(w, (size_t)n, sizeof *w, cmp_length);
    StrMap chain = {0}; /* word -> longest chain that ends with it */
    int best = 0;
    for (int k = 0; k < n; k++) {
        int longest = 1, length = (int)strlen(w[k]);
        for (int i = 0; i < length; i++) {
            char *shorter = copy_str(w[k]);
            memmove(shorter + i, shorter + i + 1, (size_t)(length - i));
            longest = imax(longest, (int)smap_get(&chain, shorter, 0) + 1);
            free(shorter);
        }
        smap_put(&chain, w[k], longest);
        best = imax(best, longest);
    }
    free(w);
    smap_free(&chain);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(4, longest_str_chain(STRS("a", "b", "ba", "bca", "bda", "bdca")));
    CHECK_INT(5, longest_str_chain(STRS("xbc", "pcxbcf", "xb", "cxbc", "pcxbc")));
    CHECK_INT(1, longest_str_chain(STRS("abcd", "dbqca")));
}
