#include "peeking_iterator.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

struct PeekingIterator {
    Iterator inner;
    int ahead;
    bool has_ahead;
};

static void advance(PeekingIterator *it) {
    it->has_ahead = it->inner.has_next(it->inner.state);
    if (it->has_ahead) it->ahead = it->inner.next(it->inner.state);
}

PeekingIterator *peeking_iterator_create(Iterator inner) {
    PeekingIterator *it = xcalloc(1, sizeof *it);
    it->inner = inner;
    advance(it);
    return it;
}

int peeking_iterator_peek(const PeekingIterator *it) { return it->ahead; }

int peeking_iterator_next(PeekingIterator *it) {
    int value = it->ahead;
    advance(it);
    return value;
}

bool peeking_iterator_has_next(const PeekingIterator *it) { return it->has_ahead; }

void peeking_iterator_free(PeekingIterator *it) { free(it); }
