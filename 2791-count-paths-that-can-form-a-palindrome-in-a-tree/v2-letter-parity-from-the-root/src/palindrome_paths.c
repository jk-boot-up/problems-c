#include "palindrome_paths.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "vec.h"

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
