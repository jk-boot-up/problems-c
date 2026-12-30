#include "lru_cache.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

typedef struct {
    int key;
    int value;
} Entry;

struct LRUCache {
    int capacity;
    int size;
    Entry *entries; /* the most recently used one last */
};

LRUCache *lru_cache_create(int capacity) {
    LRUCache *cache = xmalloc(sizeof *cache);
    *cache = (LRUCache){capacity, 0, xmalloc((size_t)capacity * sizeof(Entry))};
    return cache;
}

static void remove_at(LRUCache *cache, int i) {
    memmove(cache->entries + i, cache->entries + i + 1, (size_t)(--cache->size - i) * sizeof(Entry));
}

static int index_of(const LRUCache *cache, int key) {
    for (int i = 0; i < cache->size; i++) {
        if (cache->entries[i].key == key) return i;
    }
    return -1;
}

int lru_cache_get(LRUCache *cache, int key) {
    int i = index_of(cache, key);
    if (i < 0) return -1;
    Entry entry = cache->entries[i];
    remove_at(cache, i);
    cache->entries[cache->size++] = entry;
    return entry.value;
}

void lru_cache_put(LRUCache *cache, int key, int value) {
    int i = index_of(cache, key);
    if (i >= 0) remove_at(cache, i);
    else if (cache->size == cache->capacity) remove_at(cache, 0);
    cache->entries[cache->size++] = (Entry){key, value};
}

void lru_cache_free(LRUCache *cache) {
    free(cache->entries);
    free(cache);
}
