#include "nested_iterator.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

/* The part of a list that is still to be read. */
typedef struct {
    const NestedInteger *next, *end;
} Rest;

struct NestedIterator {
    Rest *stack;
    int size, capacity;
    const NestedInteger *ready; /* the next number, or NULL if it must still be searched */
};

static void push(NestedIterator *it, const NestedInteger *items, int count) {
    if (count == 0) return;
    if (it->size == it->capacity) {
        it->capacity = 2 * it->capacity + 4;
        it->stack = xrealloc(it->stack, (size_t)it->capacity * sizeof *it->stack);
    }
    it->stack[it->size++] = (Rest){items, items + count};
}

NestedIterator *nested_iterator_create(const NestedInteger *items, int count) {
    NestedIterator *it = xcalloc(1, sizeof *it);
    push(it, items, count);
    return it;
}

bool nested_iterator_has_next(NestedIterator *it) {
    while (!it->ready && it->size > 0) {
        Rest *top = &it->stack[it->size - 1];
        const NestedInteger *item = top->next++;
        if (top->next == top->end) it->size--;
        if (item->is_integer) it->ready = item;
        else push(it, item->items, item->count);
    }
    return it->ready != NULL;
}

int nested_iterator_next(NestedIterator *it) {
    nested_iterator_has_next(it); /* makes the next number ready */
    int value = it->ready->value;
    it->ready = NULL;
    return value;
}

void nested_iterator_free(NestedIterator *it) {
    free(it->stack);
    free(it);
}
