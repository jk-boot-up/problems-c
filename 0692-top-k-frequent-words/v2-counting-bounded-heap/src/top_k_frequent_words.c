#include "top_k_frequent_words.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

/* Returns whether a leaves the heap before b: it is less frequent or later in the alphabet. */
static bool weaker(const MapEntry *a, const MapEntry *b) {
    return a->value != b->value ? a->value < b->value : strcmp(a->str, b->str) > 0;
}

static void push(MapEntry **heap, int size, MapEntry *e) {
    int i = size;
    for (; i > 0 && weaker(e, heap[(i - 1) / 2]); i = (i - 1) / 2) heap[i] = heap[(i - 1) / 2];
    heap[i] = e;
}

/* Removes and returns the weakest of the size entries. */
static MapEntry *pop(MapEntry **heap, int size) {
    MapEntry *top = heap[0], *last = heap[--size];
    int i = 0;
    for (int child = 1; child < size; child = 2 * i + 1) {
        if (child + 1 < size && weaker(heap[child + 1], heap[child])) child++;
        if (!weaker(heap[child], last)) break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return top;
}

StrVec top_k_frequent(char *const *words, int n, int k) {
    StrMap count = {0};
    for (int i = 0; i < n; i++) ++*smap_at(&count, words[i]);
    MapEntry **heap = xmalloc((size_t)(k + 1) * sizeof *heap);
    int size = 0;
    for (MapEntry *e = smap_next(&count, NULL); e; e = smap_next(&count, e)) {
        push(heap, size++, e);
        if (size > k) pop(heap, size--);
    }
    MapEntry **best = xmalloc((size_t)k * sizeof *best);
    for (int i = size - 1; i >= 0; i--) best[i] = pop(heap, i + 1); /* the weakest word goes to the end */
    StrVec out = {0};
    for (int i = 0; i < size; i++) strvec_push(&out, copy_str(best[i]->str));
    free(best);
    free(heap);
    smap_free(&count);
    return out;
}
