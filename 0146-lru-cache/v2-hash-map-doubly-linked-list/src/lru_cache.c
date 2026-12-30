#include "lru_cache.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

typedef struct Node {
    int key;
    int value;
    struct Node *prev, *next;
} Node;

struct LRUCache {
    int capacity;
    HashMap nodes;   /* key -> address of its node */
    Node head, tail; /* sentinels; the most recently used node follows head */
};

static void unlink_node(Node *n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
}

static void add_front(LRUCache *cache, Node *n) {
    n->next = cache->head.next;
    n->prev = &cache->head;
    n->next->prev = n;
    cache->head.next = n;
}

static Node *find(const LRUCache *cache, int key) {
    return (Node *)(intptr_t)map_get(&cache->nodes, key, 0);
}

LRUCache *lru_cache_create(int capacity) {
    LRUCache *cache = xcalloc(1, sizeof *cache);
    cache->capacity = capacity;
    cache->head.next = &cache->tail;
    cache->tail.prev = &cache->head;
    return cache;
}

int lru_cache_get(LRUCache *cache, int key) {
    Node *n = find(cache, key);
    if (!n) return -1;
    unlink_node(n);
    add_front(cache, n);
    return n->value;
}

void lru_cache_put(LRUCache *cache, int key, int value) {
    Node *n = find(cache, key);
    if (n) {
        unlink_node(n);
    } else {
        n = xmalloc(sizeof *n);
        n->key = key;
        map_put(&cache->nodes, key, (long long)(intptr_t)n);
    }
    n->value = value;
    add_front(cache, n);
    if (cache->nodes.size > cache->capacity) {
        Node *lru = cache->tail.prev;
        unlink_node(lru);
        map_remove(&cache->nodes, lru->key);
        free(lru);
    }
}

void lru_cache_free(LRUCache *cache) {
    for (Node *n = cache->head.next, *next; n != &cache->tail; n = next) {
        next = n->next;
        free(n);
    }
    map_free(&cache->nodes);
    free(cache);
}
