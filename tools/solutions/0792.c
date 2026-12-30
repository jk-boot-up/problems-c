//// h
/* Returns how many of the n words can be made from s by deleting letters. The words are not empty. */
int num_matching_subseq(const char *s, char *const *words, int n);
//// v1
int num_matching_subseq(const char *s, char *const *words, int n) {
    int done = 0;
    for (int w = 0; w < n; w++) {
        const char *at = words[w];
        for (const char *c = s; *c && *at; c++) at += *c == *at;
        done += !*at;
    }
    return done;
}
//// v2
/* Returns the first of the ascending places that is larger than last, or -1. */
static int next_place(const Vec *places, int last) {
    int lo = 0, hi = places->len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (places->data[mid] > last) hi = mid; else lo = mid + 1;
    }
    return lo < places->len ? places->data[lo] : -1;
}

int num_matching_subseq(const char *s, char *const *words, int n) {
    Vec places[26] = {{0}}; /* the indices of each letter in s */
    int done = 0;
    for (int i = 0; s[i]; i++) vec_push(&places[s[i] - 'a'], i);
    for (int w = 0; w < n; w++) {
        const char *c = words[w];
        for (int last = -1; *c; c++) {
            last = next_place(&places[*c - 'a'], last);
            if (last < 0) break;
        }
        done += !*c;
    }
    for (int i = 0; i < 26; i++) vec_free(&places[i]);
    return done;
}
//// v3
int num_matching_subseq(const char *s, char *const *words, int n) {
    int first[26], *next = xmalloc((size_t)n * sizeof *next), done = 0; /* linked lists of the words that wait for a letter */
    const char **at = xmalloc((size_t)n * sizeof *at);                  /* where each word waits */
    for (int i = 0; i < 26; i++) first[i] = -1;
    for (int w = 0; w < n; w++) {
        at[w] = words[w];
        next[w] = first[*at[w] - 'a'];
        first[*at[w] - 'a'] = w;
    }
    for (; *s; s++) {
        int w = first[*s - 'a'];
        first[*s - 'a'] = -1;
        for (int following; w >= 0; w = following) {
            following = next[w];
            if (!*++at[w]) {
                done++;
                continue;
            }
            next[w] = first[*at[w] - 'a'];
            first[*at[w] - 'a'] = w;
        }
    }
    free(next);
    free(at);
    return done;
}
//// test
TEST(examples) {
    CHECK_INT(3, num_matching_subseq("abcde", STRS("a", "bb", "acd", "ace")));
    CHECK_INT(2, num_matching_subseq("dsahjpjauf", STRS("ahjpjau", "ja", "ahbwzgqnuk", "tnmlanowax")));
    CHECK_INT(1, num_matching_subseq("aab", STRS("aa", "aaa")));
}
