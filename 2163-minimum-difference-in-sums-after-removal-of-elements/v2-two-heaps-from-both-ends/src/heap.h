/*
 * Binary heap written from scratch. Every item has two sort keys and a payload; the item with the smallest key
 * (then the smallest second key) is on top. For a max-heap, push negated keys.
 *
 * Items sit in an array: the children of slot i are slots 2i + 1 and 2i + 2. A push sifts the new item up, a pop
 * moves the last item to the root and sifts it down, so both cost O(log n).
 */
#ifndef HEAP_H
#define HEAP_H

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

typedef struct {
    long long key;
    long long key2;
    long long value;
} HeapItem;

/* Start with Heap h = {0}; free with heap_free. */
typedef struct {
    HeapItem *data;
    int len;
    int cap;
} Heap;

static inline bool heap_less(HeapItem a, HeapItem b) { return a.key != b.key ? a.key < b.key : a.key2 < b.key2; }

static inline void heap_push(Heap *h, long long key, long long key2, long long value) {
    if (h->len == h->cap) {
        h->cap = h->cap ? h->cap * 2 : 8;
        h->data = xrealloc(h->data, (size_t)h->cap * sizeof *h->data);
    }
    HeapItem item = {key, key2, value};
    int i = h->len++;
    while (i > 0 && heap_less(item, h->data[(i - 1) / 2])) {
        h->data[i] = h->data[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    h->data[i] = item;
}

static inline HeapItem heap_top(const Heap *h) { return h->data[0]; }

static inline HeapItem heap_pop(Heap *h) {
    HeapItem top = h->data[0], last = h->data[--h->len];
    int i = 0;
    for (int child; (child = 2 * i + 1) < h->len; i = child) {
        if (child + 1 < h->len && heap_less(h->data[child + 1], h->data[child])) child++;
        if (!heap_less(h->data[child], last)) break;
        h->data[i] = h->data[child];
    }
    h->data[i] = last;
    return top;
}

static inline void heap_free(Heap *h) {
    free(h->data);
    *h = (Heap){0};
}

#endif
