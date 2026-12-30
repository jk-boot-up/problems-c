#include "reconstruct_itinerary.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "heap.h"
#include "util.h"
#include "vec.h"

/* A code as a number, so that a smaller number comes first in the alphabet. */
static int number_of(const char *code) {
    return code[0] << 16 | code[1] << 8 | code[2];
}

StrVec find_itinerary(char *(*tickets)[2], int n) {
    StrMap index = {0}; /* airport -> its place in next */
    Heap *next = xcalloc((size_t)n, sizeof *next); /* the destinations that are left; the value is the ticket */
    for (int i = 0; i < n; i++) {
        if (!smap_has(&index, tickets[i][0])) smap_put(&index, tickets[i][0], index.map.size);
        heap_push(&next[smap_get(&index, tickets[i][0], 0)], number_of(tickets[i][1]), 0, i);
    }
    char **stack = xmalloc((size_t)(n + 1) * sizeof *stack);
    int size = 0;
    stack[size++] = "JFK";
    StrVec route = {0}; /* from the end to the beginning */
    while (size > 0) {
        long long at = smap_get(&index, stack[size - 1], -1);
        if (at >= 0 && next[at].len > 0) {
            stack[size++] = tickets[heap_pop(&next[at]).value][1];
        } else {
            strvec_push(&route, copy_str(stack[--size]));
        }
    }
    for (int l = 0, r = route.len - 1; l < r; l++, r--) {
        char *t = route.data[l];
        route.data[l] = route.data[r];
        route.data[r] = t;
    }
    for (int i = 0; i < n; i++) heap_free(&next[i]);
    free(next);
    free(stack);
    smap_free(&index);
    return route;
}
