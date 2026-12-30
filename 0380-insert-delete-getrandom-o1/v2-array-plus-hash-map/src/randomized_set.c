#include "randomized_set.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "vec.h"

struct RandomizedSet {
    Vec values;
    HashMap index_of; /* value -> its index in values */
};

RandomizedSet *randomized_set_create(void) {
    return xcalloc(1, sizeof(RandomizedSet));
}

bool randomized_set_insert(RandomizedSet *set, int val) {
    if (map_has(&set->index_of, val)) {
        return false;
    }
    map_put(&set->index_of, val, set->values.len);
    vec_push(&set->values, val);
    return true;
}

bool randomized_set_remove(RandomizedSet *set, int val) {
    int i = (int)map_get(&set->index_of, val, -1);
    if (i < 0) {
        return false;
    }
    map_remove(&set->index_of, val);
    int last = vec_pop(&set->values);
    if (i < set->values.len) {
        set->values.data[i] = last; /* the last value fills the gap */
        map_put(&set->index_of, last, i);
    }
    return true;
}

int randomized_set_get_random(const RandomizedSet *set) {
    return set->values.data[rand() % set->values.len];
}

void randomized_set_free(RandomizedSet *set) {
    vec_free(&set->values);
    map_free(&set->index_of);
    free(set);
}
