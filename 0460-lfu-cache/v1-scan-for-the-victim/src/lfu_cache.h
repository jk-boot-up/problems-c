#ifndef LFU_CACHE_H
#define LFU_CACHE_H

/*
 * A cache that, when it is full, drops the entry that was used least often, and of several such entries the one whose last
 * use is the longest ago. Release it with lfu_cache_free.
 */
typedef struct LFUCache LFUCache;

LFUCache *lfu_cache_create(int capacity);
/* Returns the value of key, or -1. */
int lfu_cache_get(LFUCache *cache, int key);
void lfu_cache_put(LFUCache *cache, int key, int value);
void lfu_cache_free(LFUCache *cache);

#endif
