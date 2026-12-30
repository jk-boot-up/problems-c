#include "smallest_string_with_swaps.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

char *smallest_string_with_swaps(const char *s, int (*pairs)[2], int count) {
    int n = (int)strlen(s);
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[pairs[i][0]], pairs[i][1]);
        vec_push(&graph[pairs[i][1]], pairs[i][0]);
    }
    char *out = copy_str(s), *letters = xmalloc((size_t)n + 1);
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int *group = xmalloc((size_t)n * sizeof *group);
    for (int i = 0; i < n; i++) {
        if (seen[i]) continue;
        int size = 0;
        group[size++] = i;
        seen[i] = true;
        for (int k = 0; k < size; k++) {
            const Vec *next = &graph[group[k]];
            for (int e = 0; e < next->len; e++) {
                if (seen[next->data[e]]) continue;
                seen[next->data[e]] = true;
                group[size++] = next->data[e];
            }
        }
        for (int k = 0; k < size; k++) letters[k] = s[group[k]];
        sort_ints(group, size);
        qsort(letters, (size_t)size, 1, cmp_char);
        for (int k = 0; k < size; k++) out[group[k]] = letters[k];
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(letters);
    free(seen);
    free(group);
    return out;
}
