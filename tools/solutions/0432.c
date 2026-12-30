//// h
/* Counts strings. Release it with all_one_free. */
typedef struct AllOne AllOne;

AllOne *all_one_create(void);
/* Adds 1 to the count of the key, which is copied if it is new. */
void all_one_inc(AllOne *a, const char *key);
/* Subtracts 1 from the count of the key, which is known; at 0 it is removed. */
void all_one_dec(AllOne *a, const char *key);
/* Return a key with the largest and the smallest count, or "". The string is valid until the next change. */
const char *all_one_get_max_key(const AllOne *a);
const char *all_one_get_min_key(const AllOne *a);
void all_one_free(AllOne *a);
//// v1
struct AllOne {
    StrMap count;
};

AllOne *all_one_create(void) { return xcalloc(1, sizeof(AllOne)); }

void all_one_inc(AllOne *a, const char *key) { ++*smap_at(&a->count, key); }

void all_one_dec(AllOne *a, const char *key) {
    if (--*smap_at(&a->count, key) == 0) smap_remove(&a->count, key);
}

const char *all_one_get_max_key(const AllOne *a) {
    const MapEntry *best = NULL;
    for (MapEntry *e = NULL; (e = smap_next(&a->count, e));) {
        if (!best || e->value > best->value) best = e;
    }
    return best ? best->str : "";
}

const char *all_one_get_min_key(const AllOne *a) {
    const MapEntry *best = NULL;
    for (MapEntry *e = NULL; (e = smap_next(&a->count, e));) {
        if (!best || e->value < best->value) best = e;
    }
    return best ? best->str : "";
}

void all_one_free(AllOne *a) {
    smap_free(&a->count);
    free(a);
}
//// v2
typedef struct Bucket Bucket;
typedef struct Key Key;

struct Key {
    char *text;
    Bucket *bucket;
    Key *prev, *next; /* in the same bucket */
};

struct Bucket {
    int count;
    Key *keys;           /* the first one */
    Bucket *prev, *next; /* the closest smaller and larger count */
};

struct AllOne {
    Bucket ends;  /* closes the list of buckets to a ring: next is the smallest count, prev the largest one */
    StrMap where; /* text -> its Key */
};

AllOne *all_one_create(void) {
    AllOne *a = xcalloc(1, sizeof *a);
    a->ends.prev = a->ends.next = &a->ends;
    return a;
}

static Bucket *insert_after(Bucket *left, int count) {
    Bucket *b = xmalloc(sizeof *b);
    *b = (Bucket){count, NULL, left, left->next};
    left->next->prev = b;
    left->next = b;
    return b;
}

/* Takes the key out of its bucket, which is removed if it is empty then. */
static void take_out(Key *k) {
    Bucket *b = k->bucket;
    if (k->prev) k->prev->next = k->next; else b->keys = k->next;
    if (k->next) k->next->prev = k->prev;
    if (b->keys) return;
    b->prev->next = b->next;
    b->next->prev = b->prev;
    free(b);
}

static void put_in(Key *k, Bucket *b) {
    k->bucket = b;
    k->prev = NULL;
    k->next = b->keys;
    if (b->keys) b->keys->prev = k;
    b->keys = k;
}

void all_one_inc(AllOne *a, const char *key) {
    Key *k = (Key *)(intptr_t)smap_get(&a->where, key, 0);
    bool is_new = !k;
    if (is_new) {
        k = xmalloc(sizeof *k);
        k->text = copy_str(key);
        smap_put(&a->where, key, (intptr_t)k);
    }
    Bucket *from = is_new ? &a->ends : k->bucket; /* the count of ends is 0 */
    Bucket *to = from->next->count == from->count + 1 ? from->next : insert_after(from, from->count + 1);
    if (!is_new) take_out(k);
    put_in(k, to);
}

void all_one_dec(AllOne *a, const char *key) {
    Key *k = (Key *)(intptr_t)smap_get(&a->where, key, 0);
    Bucket *from = k->bucket;
    if (from->count == 1) {
        take_out(k);
        smap_remove(&a->where, key);
        free(k->text);
        free(k);
        return;
    }
    Bucket *to = from->prev->count == from->count - 1 ? from->prev : insert_after(from->prev, from->count - 1);
    take_out(k);
    put_in(k, to);
}

const char *all_one_get_max_key(const AllOne *a) { return a->ends.prev == &a->ends ? "" : a->ends.prev->keys->text; }

const char *all_one_get_min_key(const AllOne *a) { return a->ends.next == &a->ends ? "" : a->ends.next->keys->text; }

void all_one_free(AllOne *a) {
    while (a->ends.next != &a->ends) {
        Key *k = a->ends.next->keys;
        take_out(k);
        free(k->text);
        free(k);
    }
    smap_free(&a->where);
    free(a);
}
//// sub
each bucket holds the set of keys with that count, and a map finds the bucket of a key. => each bucket holds a linked list of the keys with that count, and a map finds the node of a key, which knows its bucket.
//// test
TEST(examples) {
    AllOne *a = all_one_create();
    CHECK_STR("", all_one_get_max_key(a));
    all_one_inc(a, "hello");
    all_one_inc(a, "hello");
    CHECK_STR("hello", all_one_get_max_key(a));
    CHECK_STR("hello", all_one_get_min_key(a));
    all_one_inc(a, "leet");
    CHECK_STR("hello", all_one_get_max_key(a));
    CHECK_STR("leet", all_one_get_min_key(a));
    all_one_dec(a, "leet");
    CHECK_STR("hello", all_one_get_min_key(a));
    all_one_inc(a, "x");
    all_one_inc(a, "x");
    all_one_inc(a, "x");
    all_one_dec(a, "hello");
    CHECK_STR("x", all_one_get_max_key(a));
    CHECK_STR("hello", all_one_get_min_key(a));
    all_one_dec(a, "hello");
    all_one_dec(a, "x");
    CHECK_STR("x", all_one_get_min_key(a));
    all_one_free(a);
}

TEST(matches_counters) {
    enum { KEYS = 6 };
    char *keys[KEYS] = {"a", "b", "c", "d", "e", "f"};
    int count[KEYS] = {0};
    unsigned seed = 13;
    AllOne *a = all_one_create();
    for (int call = 0; call < 500; call++) {
        seed = seed * 1103515245u + 12345u;
        int k = (int)(seed / 65536 % KEYS), least = INT_MAX, most = 0;
        seed = seed * 1103515245u + 12345u;
        bool up = count[k] == 0 || seed / 65536 % 2 == 0;
        count[k] += up ? 1 : -1;
        if (up) all_one_inc(a, keys[k]); else all_one_dec(a, keys[k]);
        for (int i = 0; i < KEYS; i++) {
            most = imax(most, count[i]);
            if (count[i] > 0) least = imin(least, count[i]);
        }
        if (most == 0) continue;
        CHECK_INT(most, count[all_one_get_max_key(a)[0] - 'a']);
        CHECK_INT(least, count[all_one_get_min_key(a)[0] - 'a']);
    }
    all_one_free(a);
}
