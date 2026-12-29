#ifndef DESIGN_HASH_SET_H
#define DESIGN_HASH_SET_H

#include <stdbool.h>

/* A set of keys from 0 to 1,000,000. Release it with my_hash_set_free. */
typedef struct MyHashSet MyHashSet;

MyHashSet *my_hash_set_create(void);
void my_hash_set_add(MyHashSet *s, int key);
/* Does nothing if the key is not in the set. */
void my_hash_set_remove(MyHashSet *s, int key);
bool my_hash_set_contains(const MyHashSet *s, int key);
void my_hash_set_free(MyHashSet *s);

#endif
