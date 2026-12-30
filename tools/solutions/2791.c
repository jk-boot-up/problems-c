//// h
/*
 * parent[i] is the parent of node i in a tree with the root 0, s[i] the letter of the edge between them. Returns the number
 * of pairs of nodes for which the letters on the path between them can be put in the order of a palindrome.
 */
long long count_palindrome_paths(const int *parent, int n, const char *s);
//// v1
long long count_palindrome_paths(const int *parent, int n, const char *s) {
    int *mask = xcalloc((size_t)n, sizeof *mask); /* parity of each letter on the way from the root */
    long long pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int v = i; v > 0; v = parent[v]) mask[i] ^= 1 << (s[v] - 'a');
        for (int j = 0; j < i; j++) {
            int odd = mask[i] ^ mask[j];
            pairs += (odd & (odd - 1)) == 0;
        }
    }
    free(mask);
    return pairs;
}
//// v2
long long count_palindrome_paths(const int *parent, int n, const char *s) {
    int *mask = xmalloc((size_t)n * sizeof *mask); /* parity of each letter on the way from the root, or -1 if not known */
    for (int i = 0; i < n; i++) mask[i] = -1;
    mask[0] = 0;
    HashMap seen = {0}; /* mask -> number of nodes with it */
    Vec path = {0};
    long long pairs = 0;
    for (int i = 0; i < n; i++) {
        int node = i;
        for (; mask[node] < 0; node = parent[node]) vec_push(&path, node);
        while (path.len > 0) { /* down again */
            int next = vec_pop(&path);
            mask[next] = mask[node] ^ 1 << (s[next] - 'a');
            node = next;
        }
        pairs += map_get(&seen, mask[i], 0);
        for (int bit = 0; bit < 26; bit++) pairs += map_get(&seen, mask[i] ^ 1 << bit, 0);
        ++*map_at(&seen, mask[i]);
    }
    free(mask);
    vec_free(&path);
    map_free(&seen);
    return pairs;
}
//// test
TEST(examples) {
    CHECK_INT(8, count_palindrome_paths(INTS(-1, 0, 0, 1, 1, 2), "acaabc"));
    CHECK_INT(10, count_palindrome_paths(INTS(-1, 0, 0, 0, 0), "aaaaa"));
    CHECK_INT(0, count_palindrome_paths(INTS(-1), "a"));
    CHECK_INT(2, count_palindrome_paths(INTS(-1, 2, 0), "xba"));
}
