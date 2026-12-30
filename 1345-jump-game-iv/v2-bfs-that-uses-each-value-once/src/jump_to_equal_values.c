#include "jump_to_equal_values.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

typedef struct {
    int *steps, *queue, tail, n;
} Search;

static void visit(Search *s, int j, int steps) {
    if (j < 0 || j == s->n || s->steps[j] >= 0) return;
    s->steps[j] = steps;
    s->queue[s->tail++] = j;
}

int min_jumps(const int *arr, int n) {
    HashMap first = {0};                          /* value -> first index with it, until the group is used */
    int *next = xmalloc((size_t)n * sizeof *next); /* next index with the same value, or -1 */
    Search s = {xmalloc((size_t)n * sizeof(int)), xmalloc((size_t)n * sizeof(int)), 0, n};
    for (int i = n - 1; i >= 0; i--) {
        next[i] = (int)map_get(&first, arr[i], -1);
        map_put(&first, arr[i], i);
        s.steps[i] = -1; /* not seen */
    }
    visit(&s, 0, 0);
    for (int head = 0; s.steps[n - 1] < 0; head++) {
        int i = s.queue[head], steps = s.steps[i] + 1;
        for (int j = (int)map_get(&first, arr[i], -1); j >= 0; j = next[j]) visit(&s, j, steps);
        map_remove(&first, arr[i]);
        visit(&s, i + 1, steps);
        visit(&s, i - 1, steps);
    }
    int result = s.steps[n - 1];
    map_free(&first);
    free(next);
    free(s.steps);
    free(s.queue);
    return result;
}
