#ifndef RANDOMIZED_SET_H
#define RANDOMIZED_SET_H

#include <stdbool.h>

/* A set of ints with random access. Release it with randomized_set_free. */
typedef struct RandomizedSet RandomizedSet;

RandomizedSet *randomized_set_create(void);
/* Returns true if val was absent and has been inserted. */
bool randomized_set_insert(RandomizedSet *set, int val);
/* Returns true if val was present and has been removed. */
bool randomized_set_remove(RandomizedSet *set, int val);
/* Returns a random element; the set must not be empty. Seed it with srand. */
int randomized_set_get_random(const RandomizedSet *set);
void randomized_set_free(RandomizedSet *set);

#endif
