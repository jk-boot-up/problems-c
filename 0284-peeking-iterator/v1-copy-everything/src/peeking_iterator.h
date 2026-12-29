#ifndef PEEKING_ITERATOR_H
#define PEEKING_ITERATOR_H

#include <stdbool.h>

/* An iterator over numbers: two functions that receive its state. next may be called only while has_next returns true. */
typedef struct {
    bool (*has_next)(void *state);
    int (*next)(void *state);
    void *state;
} Iterator;

/* An iterator that also shows its next number without moving on. Release it with peeking_iterator_free. */
typedef struct PeekingIterator PeekingIterator;

/* Reads from inner, whose state must exist as long as the new iterator. */
PeekingIterator *peeking_iterator_create(Iterator inner);
/* peek and next may be called only while peeking_iterator_has_next returns true. */
int peeking_iterator_peek(const PeekingIterator *it);
int peeking_iterator_next(PeekingIterator *it);
bool peeking_iterator_has_next(const PeekingIterator *it);
void peeking_iterator_free(PeekingIterator *it);

#endif
