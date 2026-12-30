//// h
/* A set of keys from 0 to 1,000,000. Release it with my_hash_set_free. */
typedef struct MyHashSet MyHashSet;

MyHashSet *my_hash_set_create(void);
void my_hash_set_add(MyHashSet *s, int key);
/* Does nothing if the key is not in the set. */
void my_hash_set_remove(MyHashSet *s, int key);
bool my_hash_set_contains(const MyHashSet *s, int key);
void my_hash_set_free(MyHashSet *s);
//// v1
struct MyHashSet {
    Vec keys;
};

/* Returns the index of the key, or -1. */
static int find(const MyHashSet *s, int key) {
    int i = s->keys.len - 1;
    while (i >= 0 && s->keys.data[i] != key) i--;
    return i;
}

MyHashSet *my_hash_set_create(void) { return xcalloc(1, sizeof(MyHashSet)); }

void my_hash_set_add(MyHashSet *s, int key) {
    if (find(s, key) < 0) vec_push(&s->keys, key);
}

void my_hash_set_remove(MyHashSet *s, int key) {
    int i = find(s, key);
    if (i < 0) return;
    int last = vec_pop(&s->keys);
    if (i < s->keys.len) s->keys.data[i] = last; /* the last key fills the gap */
}

bool my_hash_set_contains(const MyHashSet *s, int key) { return find(s, key) >= 0; }

void my_hash_set_free(MyHashSet *s) {
    vec_free(&s->keys);
    free(s);
}
//// v2
typedef struct Node {
    int key;
    struct Node *next;
} Node;

struct MyHashSet {
    Node **buckets;
    unsigned capacity; /* always a power of two */
    unsigned size;
};

static unsigned index_of(int key, unsigned capacity) {
    unsigned h = (unsigned)key;
    return (h ^ (h >> 16)) & (capacity - 1);
}

static void resize(MyHashSet *s) {
    unsigned capacity = 2 * s->capacity;
    Node **buckets = xcalloc(capacity, sizeof *buckets);
    for (unsigned b = 0; b < s->capacity; b++) {
        for (Node *n = s->buckets[b], *next; n; n = next) {
            next = n->next;
            unsigned i = index_of(n->key, capacity);
            n->next = buckets[i];
            buckets[i] = n;
        }
    }
    free(s->buckets);
    s->buckets = buckets;
    s->capacity = capacity;
}

MyHashSet *my_hash_set_create(void) {
    MyHashSet *s = xmalloc(sizeof *s);
    *s = (MyHashSet){xcalloc(16, sizeof(Node *)), 16, 0};
    return s;
}

void my_hash_set_add(MyHashSet *s, int key) {
    if (my_hash_set_contains(s, key)) return;
    Node *n = xmalloc(sizeof *n), **bucket = &s->buckets[index_of(key, s->capacity)];
    *n = (Node){key, *bucket};
    *bucket = n;
    if (++s->size > s->capacity * 3 / 4) resize(s);
}

bool my_hash_set_contains(const MyHashSet *s, int key) {
    for (const Node *n = s->buckets[index_of(key, s->capacity)]; n; n = n->next) {
        if (n->key == key) return true;
    }
    return false;
}

void my_hash_set_remove(MyHashSet *s, int key) {
    for (Node **link = &s->buckets[index_of(key, s->capacity)]; *link; link = &(*link)->next) {
        if ((*link)->key != key) continue;
        Node *gone = *link;
        *link = gone->next;
        free(gone);
        s->size--;
        return;
    }
}

void my_hash_set_free(MyHashSet *s) {
    for (unsigned b = 0; b < s->capacity; b++) {
        for (Node *n = s->buckets[b], *next; n; n = next) {
            next = n->next;
            free(n);
        }
    }
    free(s->buckets);
    free(s);
}
//// v3
struct MyHashSet {
    uint64_t bits[1000001 / 64 + 1];
};

MyHashSet *my_hash_set_create(void) { return xcalloc(1, sizeof(MyHashSet)); }

void my_hash_set_add(MyHashSet *s, int key) { s->bits[key / 64] |= UINT64_C(1) << key % 64; }

void my_hash_set_remove(MyHashSet *s, int key) { s->bits[key / 64] &= ~(UINT64_C(1) << key % 64); }

bool my_hash_set_contains(const MyHashSet *s, int key) { return s->bits[key / 64] >> key % 64 & 1; }

void my_hash_set_free(MyHashSet *s) { free(s); }
//// sub
One `long long` stores 64 keys => One `uint64_t` stores 64 keys
//// test
TEST(example) {
    MyHashSet *s = my_hash_set_create();
    my_hash_set_add(s, 1);
    my_hash_set_add(s, 2);
    CHECK(my_hash_set_contains(s, 1));
    CHECK(!my_hash_set_contains(s, 3));
    my_hash_set_add(s, 2);
    CHECK(my_hash_set_contains(s, 2));
    my_hash_set_remove(s, 2);
    CHECK(!my_hash_set_contains(s, 2));
    my_hash_set_remove(s, 42);
    my_hash_set_free(s);
}

TEST(many) {
    MyHashSet *s = my_hash_set_create();
    for (int k = 0; k < 3000; k++) my_hash_set_add(s, k * 32);
    for (int k = 0; k < 3000; k++) CHECK(my_hash_set_contains(s, k * 32));
    CHECK(!my_hash_set_contains(s, 1));
    my_hash_set_free(s);
}
