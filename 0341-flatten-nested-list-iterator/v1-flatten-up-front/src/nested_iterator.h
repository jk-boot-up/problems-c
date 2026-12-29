#ifndef NESTED_ITERATOR_H
#define NESTED_ITERATOR_H

#include <stdbool.h>

/* Either a number, or a list of further items, which may be nested in the same way. */
typedef struct NestedInteger {
    bool is_integer;
    int value;                         /* if it is a number */
    const struct NestedInteger *items; /* if it is a list */
    int count;
} NestedInteger;

/* Returns all numbers of a nested list from left to right. Release it with nested_iterator_free. */
typedef struct NestedIterator NestedIterator;

/* The items must exist as long as the iterator. */
NestedIterator *nested_iterator_create(const NestedInteger *items, int count);
bool nested_iterator_has_next(NestedIterator *it);
/* May be called only while nested_iterator_has_next returns true. */
int nested_iterator_next(NestedIterator *it);
void nested_iterator_free(NestedIterator *it);

#endif
