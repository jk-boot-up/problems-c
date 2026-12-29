#ifndef LRU_CACHE_H
#define LRU_CACHE_H

/* A cache that drops its least recently used entry when it is full. Release it with lru_cache_free. */
typedef struct LRUCache LRUCache;

LRUCache *lru_cache_create(int capacity);
/* Returns the value of key, or -1. */
int lru_cache_get(LRUCache *cache, int key);
void lru_cache_put(LRUCache *cache, int key, int value);
void lru_cache_free(LRUCache *cache);

#endif
