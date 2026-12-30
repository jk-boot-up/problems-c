#include "peeking_iterator.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct PeekingIterator {
    Vec values;
    int position;
};

PeekingIterator *peeking_iterator_create(Iterator inner) {
    PeekingIterator *it = xcalloc(1, sizeof *it);
    while (inner.has_next(inner.state)) vec_push(&it->values, inner.next(inner.state));
    return it;
}

int peeking_iterator_peek(const PeekingIterator *it) { return it->values.data[it->position]; }

int peeking_iterator_next(PeekingIterator *it) { return it->values.data[it->position++]; }

bool peeking_iterator_has_next(const PeekingIterator *it) { return it->position < it->values.len; }

void peeking_iterator_free(PeekingIterator *it) {
    vec_free(&it->values);
    free(it);
}
