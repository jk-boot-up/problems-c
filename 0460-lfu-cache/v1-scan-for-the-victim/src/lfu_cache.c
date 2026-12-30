#include "lfu_cache.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

typedef struct {
    int key, value, count, last_use;
} Entry;

struct LFUCache {
    int capacity, size, clock;
    HashMap index_of; /* key -> index of its entry */
    Entry entries[];
};

LFUCache *lfu_cache_create(int capacity) {
    LFUCache *cache = xcalloc(1, sizeof *cache + (size_t)capacity * sizeof(Entry));
    cache->capacity = capacity;
    return cache;
}

/* Returns the entry of key after counting this use, or NULL. */
static Entry *use(LFUCache *cache, int key) {
    int i = (int)map_get(&cache->index_of, key, -1);
    if (i < 0) return NULL;
    cache->entries[i].count++;
    cache->entries[i].last_use = ++cache->clock;
    return &cache->entries[i];
}

/* Returns the index of the entry to drop. */
static int find_victim(const LFUCache *cache) {
    int victim = 0;
    for (int i = 1; i < cache->size; i++) {
        const Entry *e = &cache->entries[i], *worst = &cache->entries[victim];
        if (e->count < worst->count || (e->count == worst->count && e->last_use < worst->last_use)) victim = i;
    }
    return victim;
}

int lfu_cache_get(LFUCache *cache, int key) {
    const Entry *entry = use(cache, key);
    return entry ? entry->value : -1;
}

void lfu_cache_put(LFUCache *cache, int key, int value) {
    Entry *entry = use(cache, key);
    if (entry) {
        entry->value = value;
        return;
    }
    int i = cache->size;
    if (cache->size == cache->capacity) {
        i = find_victim(cache);
        map_remove(&cache->index_of, cache->entries[i].key);
    } else {
        cache->size++;
    }
    cache->entries[i] = (Entry){key, value, 1, ++cache->clock};
    map_put(&cache->index_of, key, i);
}

void lfu_cache_free(LFUCache *cache) {
    map_free(&cache->index_of);
    free(cache);
}
