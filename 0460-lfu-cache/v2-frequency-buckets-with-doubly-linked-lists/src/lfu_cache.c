#include "lfu_cache.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

typedef struct Node {
    int key, value, freq;
    struct Node *prev, *next;
} Node;

struct LFUCache {
    int capacity, min_freq;
    HashMap nodes; /* key -> address of its node */
    HashMap lists; /* use count -> address of a sentinel; its ring holds the nodes, the newest behind it */
};

/* Returns the list for this use count and creates it if needed. */
static Node *list_for(LFUCache *cache, int freq) {
    Node *list = (Node *)(intptr_t)map_get(&cache->lists, freq, 0);
    if (!list) {
        list = xcalloc(1, sizeof *list);
        list->prev = list->next = list;
        map_put(&cache->lists, freq, (intptr_t)list);
    }
    return list;
}

static void add_front(Node *list, Node *n) {
    n->prev = list;
    n->next = list->next;
    list->next->prev = n;
    list->next = n;
}

static void unlink_node(Node *n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
}

/* Returns the node of key after moving it to the next list, or NULL. */
static Node *use(LFUCache *cache, int key) {
    Node *n = (Node *)(intptr_t)map_get(&cache->nodes, key, 0);
    if (!n) return NULL;
    Node *list = list_for(cache, n->freq);
    unlink_node(n);
    if (list->next == list && cache->min_freq == n->freq) cache->min_freq++; /* the list is empty now */
    add_front(list_for(cache, ++n->freq), n);
    return n;
}

LFUCache *lfu_cache_create(int capacity) {
    LFUCache *cache = xcalloc(1, sizeof *cache);
    cache->capacity = capacity;
    return cache;
}

int lfu_cache_get(LFUCache *cache, int key) {
    const Node *n = use(cache, key);
    return n ? n->value : -1;
}

void lfu_cache_put(LFUCache *cache, int key, int value) {
    Node *n = use(cache, key);
    if (n) {
        n->value = value;
        return;
    }
    if (cache->nodes.size == cache->capacity) {
        Node *victim = list_for(cache, cache->min_freq)->prev;
        unlink_node(victim);
        map_remove(&cache->nodes, victim->key);
        free(victim);
    }
    n = xmalloc(sizeof *n);
    *n = (Node){.key = key, .value = value, .freq = 1};
    map_put(&cache->nodes, key, (intptr_t)n);
    add_front(list_for(cache, 1), n);
    cache->min_freq = 1;
}

void lfu_cache_free(LFUCache *cache) {
    for (MapEntry *e = map_next(&cache->nodes, NULL); e; e = map_next(&cache->nodes, e)) free((Node *)(intptr_t)e->value);
    for (MapEntry *e = map_next(&cache->lists, NULL); e; e = map_next(&cache->lists, e)) free((Node *)(intptr_t)e->value);
    map_free(&cache->nodes);
    map_free(&cache->lists);
    free(cache);
}
