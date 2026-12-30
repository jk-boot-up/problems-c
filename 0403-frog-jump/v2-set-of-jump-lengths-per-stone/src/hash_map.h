/*
 * Hash tables written from scratch, showing the core idea:
 *
 *  - Buckets:    an array of slots. A key's hash picks the slot: index = spread(hash) & (capacity - 1).
 *                The capacity is a power of two, so the AND keeps the low bits and acts as a cheap modulo.
 *  - Spreading:  h ^ (h >> 16) mixes the high bits into the low bits.
 *  - Collisions: keys that land in the same bucket are chained in a singly linked list.
 *  - Resizing:   when size exceeds capacity * 0.75 the array doubles and every entry is re-bucketed, which
 *                keeps chains short, so get/put/remove stay O(1) on average.
 *
 * HashMap maps long long -> long long. StrMap maps strings (copied into the map) -> long long.
 * A set is a map whose values are ignored: use map_add / smap_add. Free with map_free / smap_free.
 */
#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

typedef struct MapEntry {
    long long key;
    char *str; /* the key of a StrMap; NULL in a HashMap */
    long long value;
    uint32_t hash;
    struct MapEntry *next;
} MapEntry;

typedef struct {
    MapEntry **buckets; /* NULL until the first insertion */
    int capacity;
    int size;
} HashMap;

typedef struct {
    HashMap map;
} StrMap;

static inline uint32_t map_spread(uint32_t h) { return h ^ (h >> 16); }

static inline uint32_t map_hash_int(long long key) {
    if (key >= INT32_MIN && key <= INT32_MAX) return map_spread((uint32_t)key);
    unsigned long long k = (unsigned long long)key;
    return map_spread((uint32_t)(k ^ (k >> 32)));
}

static inline uint32_t map_hash_str(const char *s) {
    uint32_t h = 0;
    while (*s) h = 31 * h + (unsigned char)*s++;
    return map_spread(h);
}

static inline MapEntry *map_find_hashed(const HashMap *m, uint32_t hash, long long key, const char *str) {
    if (!m->buckets) return NULL;
    for (MapEntry *e = m->buckets[hash & (uint32_t)(m->capacity - 1)]; e; e = e->next) {
        if (e->hash == hash && (str ? strcmp(e->str, str) == 0 : e->key == key)) return e;
    }
    return NULL;
}

/* Doubles the bucket array and moves every entry to its bucket in the new array. */
static inline void map_grow(HashMap *m) {
    int capacity = m->capacity ? m->capacity * 2 : 16;
    MapEntry **buckets = xcalloc((size_t)capacity, sizeof *buckets);
    for (int i = 0; i < m->capacity; i++) {
        for (MapEntry *e = m->buckets[i], *next; e; e = next) {
            next = e->next;
            uint32_t b = e->hash & (uint32_t)(capacity - 1);
            e->next = buckets[b];
            buckets[b] = e;
        }
    }
    free(m->buckets);
    m->buckets = buckets;
    m->capacity = capacity;
}

/* Returns the value slot of the key, inserting it with value 0 if it is absent. */
static inline long long *map_slot_hashed(HashMap *m, uint32_t hash, long long key, const char *str) {
    MapEntry *e = map_find_hashed(m, hash, key, str);
    if (e) return &e->value;
    if (m->size + 1 > m->capacity / 4 * 3) map_grow(m);
    e = xcalloc(1, sizeof *e);
    e->key = key;
    e->hash = hash;
    if (str) {
        e->str = xmalloc(strlen(str) + 1);
        strcpy(e->str, str);
    }
    uint32_t b = hash & (uint32_t)(m->capacity - 1);
    e->next = m->buckets[b]; /* prepend to the chain */
    m->buckets[b] = e;
    m->size++;
    return &e->value;
}

static inline bool map_remove_hashed(HashMap *m, uint32_t hash, long long key, const char *str) {
    if (!m->buckets) return false;
    for (MapEntry **p = &m->buckets[hash & (uint32_t)(m->capacity - 1)]; *p; p = &(*p)->next) {
        MapEntry *e = *p;
        if (e->hash == hash && (str ? strcmp(e->str, str) == 0 : e->key == key)) {
            *p = e->next;
            free(e->str);
            free(e);
            m->size--;
            return true;
        }
    }
    return false;
}

/* Removes every entry and releases the memory; the map can be used again afterwards. */
static inline void map_free(HashMap *m) {
    for (int i = 0; i < m->capacity; i++) {
        for (MapEntry *e = m->buckets[i], *next; e; e = next) {
            next = e->next;
            free(e->str);
            free(e);
        }
    }
    free(m->buckets);
    *m = (HashMap){0};
}

/* Visits every entry: start with map_next(m, NULL); returns NULL after the last one. */
static inline MapEntry *map_next(const HashMap *m, const MapEntry *e) {
    if (e && e->next) return e->next;
    int i = e ? (int)(e->hash & (uint32_t)(m->capacity - 1)) + 1 : 0;
    for (; i < m->capacity; i++) {
        if (m->buckets[i]) return m->buckets[i];
    }
    return NULL;
}

/* ---- HashMap: integer keys. Start with HashMap m = {0}; ---- */

/* Pointer to the value of key, or NULL if it is absent. */
static inline long long *map_find(const HashMap *m, long long key) {
    MapEntry *e = map_find_hashed(m, map_hash_int(key), key, NULL);
    return e ? &e->value : NULL;
}

static inline bool map_has(const HashMap *m, long long key) { return map_find(m, key) != NULL; }

static inline long long map_get(const HashMap *m, long long key, long long fallback) {
    long long *v = map_find(m, key);
    return v ? *v : fallback;
}

/* Pointer to the value of key, inserted as 0 if absent; ++*map_at(&m, k) counts occurrences. */
static inline long long *map_at(HashMap *m, long long key) { return map_slot_hashed(m, map_hash_int(key), key, NULL); }

static inline void map_put(HashMap *m, long long key, long long value) { *map_at(m, key) = value; }

/* Set insertion: returns true if key was not present before. */
static inline bool map_add(HashMap *m, long long key) {
    int before = m->size;
    map_at(m, key);
    return m->size > before;
}

static inline bool map_remove(HashMap *m, long long key) { return map_remove_hashed(m, map_hash_int(key), key, NULL); }

/* ---- StrMap: string keys. Start with StrMap m = {0}; ---- */

static inline long long *smap_find(const StrMap *m, const char *key) {
    MapEntry *e = map_find_hashed(&m->map, map_hash_str(key), 0, key);
    return e ? &e->value : NULL;
}

static inline bool smap_has(const StrMap *m, const char *key) { return smap_find(m, key) != NULL; }

static inline long long smap_get(const StrMap *m, const char *key, long long fallback) {
    long long *v = smap_find(m, key);
    return v ? *v : fallback;
}

static inline long long *smap_at(StrMap *m, const char *key) { return map_slot_hashed(&m->map, map_hash_str(key), 0, key); }

static inline void smap_put(StrMap *m, const char *key, long long value) { *smap_at(m, key) = value; }

static inline bool smap_add(StrMap *m, const char *key) {
    int before = m->map.size;
    smap_at(m, key);
    return m->map.size > before;
}

static inline bool smap_remove(StrMap *m, const char *key) { return map_remove_hashed(&m->map, map_hash_str(key), 0, key); }

static inline MapEntry *smap_next(const StrMap *m, const MapEntry *e) { return map_next(&m->map, e); }

static inline void smap_free(StrMap *m) { map_free(&m->map); }

#endif
