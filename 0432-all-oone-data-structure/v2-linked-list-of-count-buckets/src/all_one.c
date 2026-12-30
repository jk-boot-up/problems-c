#include "all_one.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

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
