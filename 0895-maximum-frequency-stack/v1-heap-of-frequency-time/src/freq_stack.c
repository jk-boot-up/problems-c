#include "freq_stack.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "heap.h"

struct FreqStack {
    HashMap count;
    Heap heap; /* the highest frequency on top, then the latest time */
    int time;
};

FreqStack *freq_stack_create(void) { return xcalloc(1, sizeof(FreqStack)); }

void freq_stack_push(FreqStack *s, int val) {
    heap_push(&s->heap, -++*map_at(&s->count, val), -s->time++, val);
}

int freq_stack_pop(FreqStack *s) {
    int val = (int)heap_pop(&s->heap).value;
    --*map_at(&s->count, val);
    return val;
}

void freq_stack_free(FreqStack *s) {
    map_free(&s->count);
    heap_free(&s->heap);
    free(s);
}
