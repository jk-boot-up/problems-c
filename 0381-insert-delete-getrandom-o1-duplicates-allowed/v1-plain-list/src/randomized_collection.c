#include "randomized_collection.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

struct RandomizedCollection {
    Vec values;
};

static int index_of(const RandomizedCollection *c, int val) {
    for (int i = 0; i < c->values.len; i++) {
        if (c->values.data[i] == val) return i;
    }
    return -1;
}

RandomizedCollection *randomized_collection_create(void) { return xcalloc(1, sizeof(RandomizedCollection)); }

bool randomized_collection_insert(RandomizedCollection *c, int val) {
    bool is_new = index_of(c, val) < 0;
    vec_push(&c->values, val);
    return is_new;
}

bool randomized_collection_remove(RandomizedCollection *c, int val) {
    int i = index_of(c, val), *data = c->values.data;
    if (i < 0) return false;
    memmove(data + i, data + i + 1, (size_t)(--c->values.len - i) * sizeof *data);
    return true;
}

int randomized_collection_get_random(const RandomizedCollection *c) { return c->values.data[rand() % c->values.len]; }

void randomized_collection_free(RandomizedCollection *c) {
    vec_free(&c->values);
    free(c);
}
