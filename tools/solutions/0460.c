//// h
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
//// v1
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
//// v2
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
//// test
TEST(example) {
    LFUCache *c = lfu_cache_create(2);
    lfu_cache_put(c, 1, 1);
    lfu_cache_put(c, 2, 2);
    CHECK_INT(1, lfu_cache_get(c, 1));
    lfu_cache_put(c, 3, 3);
    CHECK_INT(-1, lfu_cache_get(c, 2));
    CHECK_INT(3, lfu_cache_get(c, 3));
    lfu_cache_put(c, 4, 4);
    CHECK_INT(-1, lfu_cache_get(c, 1));
    CHECK_INT(3, lfu_cache_get(c, 3));
    CHECK_INT(4, lfu_cache_get(c, 4));
    lfu_cache_free(c);
}

TEST(single_entry) {
    LFUCache *c = lfu_cache_create(1);
    lfu_cache_put(c, 5, 1);
    lfu_cache_put(c, 5, 2);
    CHECK_INT(2, lfu_cache_get(c, 5));
    lfu_cache_put(c, 6, 9);
    CHECK_INT(-1, lfu_cache_get(c, 5));
    lfu_cache_free(c);
}
