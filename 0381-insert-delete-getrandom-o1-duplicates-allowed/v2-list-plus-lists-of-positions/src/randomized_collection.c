#include "randomized_collection.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "vec.h"

struct RandomizedCollection {
    Vec values;
    Vec slots;       /* where the index of each element stands in the list of its value */
    HashMap list_of; /* value -> number of its list */
    Vec2 lists;      /* the indices of all elements with this value */
};

RandomizedCollection *randomized_collection_create(void) { return xcalloc(1, sizeof(RandomizedCollection)); }

bool randomized_collection_insert(RandomizedCollection *c, int val) {
    if (!map_has(&c->list_of, val)) {
        map_put(&c->list_of, val, c->lists.len);
        vec2_push(&c->lists, (Vec){0});
    }
    Vec *list = &c->lists.data[map_get(&c->list_of, val, 0)];
    vec_push(&c->slots, list->len);
    vec_push(list, c->values.len);
    vec_push(&c->values, val);
    return list->len == 1;
}

bool randomized_collection_remove(RandomizedCollection *c, int val) {
    const long long *number = map_find(&c->list_of, val);
    if (!number || c->lists.data[*number].len == 0) return false;
    int hole = vec_pop(&c->lists.data[*number]);
    int last = vec_pop(&c->values), slot = vec_pop(&c->slots);
    if (hole < c->values.len) { /* the last element moves into the hole */
        c->values.data[hole] = last;
        c->slots.data[hole] = slot;
        c->lists.data[map_get(&c->list_of, last, 0)].data[slot] = hole;
    }
    return true;
}

int randomized_collection_get_random(const RandomizedCollection *c) { return c->values.data[rand() % c->values.len]; }

void randomized_collection_free(RandomizedCollection *c) {
    vec_free(&c->values);
    vec_free(&c->slots);
    map_free(&c->list_of);
    vec2_free(&c->lists);
    free(c);
}
