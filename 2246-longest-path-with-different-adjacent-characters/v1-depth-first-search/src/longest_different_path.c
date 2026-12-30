#include "longest_different_path.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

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
