#ifndef DESIGN_HASH_MAP_H
#define DESIGN_HASH_MAP_H

/* A map from keys (0 to 1,000,000) to values. Release it with design_hash_map_free. */
typedef struct DesignHashMap DesignHashMap;

DesignHashMap *design_hash_map_create(void);
void design_hash_map_put(DesignHashMap *m, int key, int value);
/* Returns the value of the key, or -1. */
int design_hash_map_get(const DesignHashMap *m, int key);
void design_hash_map_remove(DesignHashMap *m, int key);
void design_hash_map_free(DesignHashMap *m);

#endif
