#ifndef RANDOMIZED_COLLECTION_H
#define RANDOMIZED_COLLECTION_H

#include <stdbool.h>

/* A collection of ints that may contain a value several times. Release it with randomized_collection_free. */
typedef struct RandomizedCollection RandomizedCollection;

RandomizedCollection *randomized_collection_create(void);
/* Adds val and returns true if it was not there before. */
bool randomized_collection_insert(RandomizedCollection *c, int val);
/* Removes val once and returns true if it was there. */
bool randomized_collection_remove(RandomizedCollection *c, int val);
/* Returns a random element; the collection must not be empty. Seed it with srand. */
int randomized_collection_get_random(const RandomizedCollection *c);
void randomized_collection_free(RandomizedCollection *c);

#endif
