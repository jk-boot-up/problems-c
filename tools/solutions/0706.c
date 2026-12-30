//// h
/* A map from keys (0 to 1,000,000) to values. Release it with design_hash_map_free. */
typedef struct DesignHashMap DesignHashMap;

DesignHashMap *design_hash_map_create(void);
void design_hash_map_put(DesignHashMap *m, int key, int value);
/* Returns the value of the key, or -1. */
int design_hash_map_get(const DesignHashMap *m, int key);
void design_hash_map_remove(DesignHashMap *m, int key);
void design_hash_map_free(DesignHashMap *m);
//// v1
#define KEYS 1000001

struct DesignHashMap {
    int values[KEYS]; /* -1 for a key without a value */
};

DesignHashMap *design_hash_map_create(void) {
    DesignHashMap *m = xmalloc(sizeof *m);
    for (int key = 0; key < KEYS; key++) m->values[key] = -1;
    return m;
}

void design_hash_map_put(DesignHashMap *m, int key, int value) { m->values[key] = value; }

int design_hash_map_get(const DesignHashMap *m, int key) { return m->values[key]; }

void design_hash_map_remove(DesignHashMap *m, int key) { m->values[key] = -1; }

void design_hash_map_free(DesignHashMap *m) { free(m); }
//// v2
typedef struct Node {
    int key, value;
    struct Node *next;
} Node;

struct DesignHashMap {
    Node **buckets;
    int capacity; /* always a power of two */
    int size;
};

DesignHashMap *design_hash_map_create(void) {
    DesignHashMap *m = xmalloc(sizeof *m);
    *m = (DesignHashMap){xcalloc(16, sizeof(Node *)), 16, 0};
    return m;
}

/* Returns the link that points to the node with this key, or the NULL link at the end of its chain. */
static Node **link_to(const DesignHashMap *m, int key) {
    Node **link = &m->buckets[(key ^ key >> 16) & (m->capacity - 1)];
    while (*link && (*link)->key != key) link = &(*link)->next;
    return link;
}

static void resize(DesignHashMap *m) {
    DesignHashMap larger = {xcalloc((size_t)m->capacity * 2, sizeof(Node *)), m->capacity * 2, m->size};
    for (int i = 0; i < m->capacity; i++) {
        for (Node *n = m->buckets[i], *next; n; n = next) {
            next = n->next;
            n->next = NULL;
            *link_to(&larger, n->key) = n;
        }
    }
    free(m->buckets);
    *m = larger;
}

void design_hash_map_put(DesignHashMap *m, int key, int value) {
    Node **link = link_to(m, key);
    if (*link) {
        (*link)->value = value;
        return;
    }
    *link = xmalloc(sizeof **link);
    **link = (Node){key, value, NULL};
    if (++m->size > m->capacity * 3 / 4) resize(m);
}

int design_hash_map_get(const DesignHashMap *m, int key) {
    const Node *n = *link_to(m, key);
    return n ? n->value : -1;
}

void design_hash_map_remove(DesignHashMap *m, int key) {
    Node **link = link_to(m, key), *n = *link;
    if (!n) return;
    *link = n->next;
    free(n);
    m->size--;
}

void design_hash_map_free(DesignHashMap *m) {
    for (int i = 0; i < m->capacity; i++) {
        for (Node *n = m->buckets[i], *next; n; n = next) {
            next = n->next;
            free(n);
        }
    }
    free(m->buckets);
    free(m);
}
//// test
TEST(example) {
    DesignHashMap *m = design_hash_map_create();
    design_hash_map_put(m, 1, 1);
    design_hash_map_put(m, 2, 2);
    CHECK_INT(1, design_hash_map_get(m, 1));
    CHECK_INT(-1, design_hash_map_get(m, 3));
    design_hash_map_put(m, 2, 1);
    CHECK_INT(1, design_hash_map_get(m, 2));
    design_hash_map_remove(m, 2);
    CHECK_INT(-1, design_hash_map_get(m, 2));
    design_hash_map_free(m);
}

TEST(many_keys_and_collisions) {
    DesignHashMap *m = design_hash_map_create();
    for (int k = 0; k < 5000; k++) design_hash_map_put(m, k * 16, k);
    for (int k = 0; k < 5000; k++) CHECK_INT(k, design_hash_map_get(m, k * 16));
    for (int k = 0; k < 5000; k += 2) design_hash_map_remove(m, k * 16);
    CHECK_INT(-1, design_hash_map_get(m, 0));
    CHECK_INT(1, design_hash_map_get(m, 16));
    design_hash_map_free(m);
}
