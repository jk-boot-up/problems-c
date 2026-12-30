#include "smallest_string_with_swaps.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

char *smallest_string_with_swaps(const char *s, int (*pairs)[2], int count) {
    int n = (int)strlen(s), *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < count; i++) parent[find(parent, pairs[i][0])] = find(parent, pairs[i][1]);
    Heap *letters = xcalloc((size_t)n, sizeof *letters); /* one per group */
    char *out = copy_str(s);
    for (int i = 0; i < n; i++) heap_push(&letters[find(parent, i)], s[i], 0, 0);
    for (int i = 0; i < n; i++) out[i] = (char)heap_pop(&letters[find(parent, i)]).key;
    for (int i = 0; i < n; i++) heap_free(&letters[i]);
    free(letters);
    free(parent);
    return out;
}
