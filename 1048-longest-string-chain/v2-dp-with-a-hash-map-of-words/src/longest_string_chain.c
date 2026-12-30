#include "longest_string_chain.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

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
