#include "design_hash_map.h"

#include <stdlib.h>

#include "alloc.h"

#define KEYS 1000001

struct DesignHashMap {
    int values[KEYS]; /* -1 for a key without a value */
};

DesignHashMap *design_hash_map_create(void) {
    DesignHashMap *m = xmalloc(sizeof *m);
    for (int key = 0; key < KEYS; key++) m->values[key] = -1;
    return m;
}

void design_hash_map_put(DesignHashMap *m, int key, int value) { m->values[key] = value; }

int design_hash_map_get(const DesignHashMap *m, int key) { return m->values[key]; }

void design_hash_map_remove(DesignHashMap *m, int key) { m->values[key] = -1; }

void design_hash_map_free(DesignHashMap *m) { free(m); }
