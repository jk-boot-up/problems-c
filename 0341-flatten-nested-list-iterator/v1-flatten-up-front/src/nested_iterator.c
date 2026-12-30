#include "nested_iterator.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct NestedIterator {
    Vec flat;
    int position;
};

static void flatten(const NestedInteger *items, int count, Vec *flat) {
    for (int i = 0; i < count; i++) {
        if (items[i].is_integer) vec_push(flat, items[i].value);
        else flatten(items[i].items, items[i].count, flat);
    }
}

NestedIterator *nested_iterator_create(const NestedInteger *items, int count) {
    NestedIterator *it = xcalloc(1, sizeof *it);
    flatten(items, count, &it->flat);
    return it;
}

bool nested_iterator_has_next(NestedIterator *it) { return it->position < it->flat.len; }

int nested_iterator_next(NestedIterator *it) { return it->flat.data[it->position++]; }

void nested_iterator_free(NestedIterator *it) {
    vec_free(&it->flat);
    free(it);
}
