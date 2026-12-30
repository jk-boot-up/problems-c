//// h
/*
 * parent[i] is the parent of node i in a tree with the root 0, s[i] its letter. Returns the number of nodes on the longest
 * path on which neighbours have different letters.
 */
int longest_path(const int *parent, int n, const char *s);
//// v1
/* Returns the number of nodes on the longest valid way down from node u. */
static int chain(const Vec *children, const char *s, int u, int *best) {
    int longest = 0, second = 0;
    for (int i = 0; i < children[u].len; i++) {
        int v = children[u].data[i], length = chain(children, s, v, best);
        if (s[u] == s[v]) continue;
        if (length > longest) {
            second = longest;
            longest = length;
        } else {
            second = imax(second, length);
        }
    }
    *best = imax(*best, longest + second + 1);
    return longest + 1;
}

int longest_path(const int *parent, int n, const char *s) {
    Vec *children = xcalloc((size_t)n, sizeof *children);
    int best = 0;
    for (int i = 1; i < n; i++) vec_push(&children[parent[i]], i);
    chain(children, s, 0, &best);
    for (int i = 0; i < n; i++) vec_free(&children[i]);
    free(children);
    return best;
}
//// v2
int longest_path(const int *parent, int n, const char *s) {
    int *open = xcalloc((size_t)n, sizeof *open), *chain = xmalloc((size_t)n * sizeof *chain), best = 1;
    for (int i = 1; i < n; i++) open[parent[i]]++;
    for (int i = 0; i < n; i++) chain[i] = 1;
    for (int leaf = 0; leaf < n; leaf++) {
        if (open[leaf] != 0) continue;
        for (int u = leaf; u > 0; u = parent[u]) {
            int p = parent[u];
            open[u] = -1; /* done */
            if (s[u] != s[p]) {
                best = imax(best, chain[p] + chain[u]);
                chain[p] = imax(chain[p], chain[u] + 1);
            }
            if (--open[p] > 0) break;
        }
    }
    free(open);
    free(chain);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, longest_path(INTS(-1, 0, 0, 1, 1, 2), "abacbe"));
    CHECK_INT(3, longest_path(INTS(-1, 0, 0, 0), "aabc"));
    CHECK_INT(1, longest_path(INTS(-1), "z"));
    CHECK_INT(1, longest_path(INTS(-1, 0, 1), "aaa"));
    CHECK_INT(5, longest_path(INTS(-1, 0, 1, 0, 3), "abcde"));
}
