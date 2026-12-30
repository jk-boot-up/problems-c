//// h
/* A cache that drops its least recently used entry when it is full. Release it with lru_cache_free. */
typedef struct LRUCache LRUCache;

LRUCache *lru_cache_create(int capacity);
/* Returns the value of key, or -1. */
int lru_cache_get(LRUCache *cache, int key);
void lru_cache_put(LRUCache *cache, int key, int value);
void lru_cache_free(LRUCache *cache);
//// v1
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
//// v2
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
//// sub
 No `java.util.LinkedHashMap` is used. => 
//// test
TEST(example) {
    LRUCache *c = lru_cache_create(2);
    lru_cache_put(c, 1, 1);
    lru_cache_put(c, 2, 2);
    CHECK_INT(1, lru_cache_get(c, 1));
    lru_cache_put(c, 3, 3);
    CHECK_INT(-1, lru_cache_get(c, 2));
    lru_cache_put(c, 4, 4);
    CHECK_INT(-1, lru_cache_get(c, 1));
    CHECK_INT(3, lru_cache_get(c, 3));
    CHECK_INT(4, lru_cache_get(c, 4));
    lru_cache_free(c);
}

TEST(update_refreshes_recency) {
    LRUCache *c = lru_cache_create(2);
    lru_cache_put(c, 1, 1);
    lru_cache_put(c, 2, 2);
    lru_cache_put(c, 1, 10);
    lru_cache_put(c, 3, 3);
    CHECK_INT(10, lru_cache_get(c, 1));
    CHECK_INT(-1, lru_cache_get(c, 2));
    lru_cache_free(c);
}
