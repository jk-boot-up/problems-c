#include "randomized_set.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

struct RandomizedSet {
    Vec values;
};

static int index_of(const RandomizedSet *set, int val) {
    for (int i = 0; i < set->values.len; i++) {
        if (set->values.data[i] == val) return i;
    }
    return -1;
}

RandomizedSet *randomized_set_create(void) {
    return xcalloc(1, sizeof(RandomizedSet));
}

bool randomized_set_insert(RandomizedSet *set, int val) {
    if (index_of(set, val) >= 0) return false;
    vec_push(&set->values, val);
    return true;
}

bool randomized_set_remove(RandomizedSet *set, int val) {
    int i = index_of(set, val);
    if (i < 0) return false;
    int *data = set->values.data;
    memmove(data + i, data + i + 1, (size_t)(--set->values.len - i) * sizeof *data);
    return true;
}

int randomized_set_get_random(const RandomizedSet *set) {
    return set->values.data[rand() % set->values.len];
}

void randomized_set_free(RandomizedSet *set) {
    vec_free(&set->values);
    free(set);
}
