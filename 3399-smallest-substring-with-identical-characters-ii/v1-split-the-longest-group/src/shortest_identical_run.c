#include "shortest_identical_run.h"

#include <string.h>

#include "heap.h"
#include "util.h"

int min_length(const char *s, int num_ops) {
    int n = (int)strlen(s), odd = 0;
    for (int i = 0; i < n; i++) odd += s[i] - '0' != i % 2;
    if (imin(odd, n - odd) <= num_ops) return 1;
    Heap groups = {0}; /* -longest piece, length of the group, number of pieces */
    for (int i = 1, from = 0; i <= n; i++) {
        if (s[i] == s[from]) continue;
        heap_push(&groups, from - i, i - from, 1);
        from = i;
    }
    while (num_ops-- > 0) {
        HeapItem g = heap_pop(&groups);
        heap_push(&groups, -(g.key2 / (g.value + 1)), g.key2, g.value + 1);
    }
    int longest = (int)-heap_top(&groups).key;
    heap_free(&groups);
    return imax(2, longest);
}
